#pragma once

#include <Database.hpp>

#include <chrono>
#include <cstdint>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>

namespace Auth {

    using TimePoint = std::chrono::system_clock::time_point;

    /// <summary>
    /// 
    /// Formats a TimePoint (Unix format) into GMC
    /// RFC 1123 format. 
    /// 
    /// </summary>
    /// <param name="tm"></param>
    /// <returns>GMC RFC 1123 time based off tm</returns>
    std::string formatToGMT(const TimePoint& tm);

    /// <summary>
    /// 
    /// This handles the Session information. It is moveable
    /// and copyable. The session's operations include: 
    ///  - Construction (default, and specified)
    ///  - Get the id
    ///  - Get the user id
    ///  - Get the creation time
    ///  - Get the last accessed time
    ///  - Gets the expiration time
    ///  - Check if session is still valid
    ///  - Check if the session is expired
    ///  - Update the last accessed time
    ///  - Force the session to logout 
    /// 
    /// </summary>
    class Session {
    public:

        Session() = default;

        Session(const std::string& sessionId, uint64_t userId,
            TimePoint expiresAt);
        Session(const std::string& sessionId, uint64_t userId,
            TimePoint createdAt, TimePoint lastAccessed, 
            TimePoint expiresAt, bool valid);

        Session(const Session&) = default;
        Session& operator=(const Session&) = default;

        Session(Session&&) noexcept = default;
        Session& operator=(Session&&) noexcept = default;

        ~Session() = default;

        /// Unique session token.

        /// <summary>
        /// 
        /// Gets the unique token id. 
        /// 
        /// </summary>
        /// <returns>The unique token</returns>
        [[nodiscard]] const std::string& id() const noexcept;

        /// <summary>
        /// 
        /// Gets the userId corresponding to this Session.
        /// 
        /// </summary>
        /// <returns>The userId corresponding to this Session</returns>
        [[nodiscard]] uint64_t userId() const noexcept;

        /// <summary>
        /// 
        /// Gets the creation time of the session. 
        /// 
        /// </summary>
        /// <returns>The creation time of the session</returns>
        [[nodiscard]] TimePoint createdAt() const noexcept;

        /// <summary>
        /// 
        /// Gets the last time the session was accessed. 
        /// 
        /// </summary>
        /// <returns>The last access time</returns>
        [[nodiscard]] TimePoint lastAccessed() const noexcept;

        /// <summary>
        /// 
        /// Gets the expiration time.
        /// 
        /// </summary>
        /// <returns>The expiration time</returns>
        [[nodiscard]] TimePoint expiresAt() const noexcept;

        /// <summary>
        /// 
        /// Whether the session has been invalidated.
        /// 
        /// </summary>
        /// <returns>If the session is valid</returns>
        [[nodiscard]] bool valid() const noexcept;

        /// <summary>
        /// 
        /// Checks whether the session is expired.
        /// 
        /// </summary>
        /// <returns>Whether the session is expired</returns>
        [[nodiscard]] bool expired() const noexcept;

        /// <summary>
        /// 
        /// Update last access timestamp.
        /// 
        /// </summary>
        void touch();

        /// <summary>
        /// 
        /// Force logout.
        /// 
        /// </summary>
        void invalidate();

    private:
        std::string _session_id;

        uint64_t _user_id = 0;

        TimePoint _created_at{};
        TimePoint _last_accessed{};
        TimePoint _expires_at{};

        bool _valid = true;
    };

    /// <summary>
    /// 
    /// The Session Manager handles all the sessions. It
    /// is non-moveable, and non-copyable. It is multithread
    /// safe. Operations include:
    ///  - Construction (with Database reference)
    ///  - Create a session
    ///  - Insert a session
    ///  - Authenticate a session
    ///  - Lookup sessions (optional or not)
    ///  - Invalidate/remove sessions
    ///  - Cleanup expired sessions
    ///  - Remove all sessions
    ///  - Load sessions (from Database)
    ///  - Save sessions (to Database)
    ///  - Save all sessions (to Database)
    ///  - Get the amount of sessions
    /// 
    /// If you are saving/loading to/from the database it expects
    /// a table consisting of:
    /// "
    /// CREATE TABLE sessions (
    ///  primary_id BIGSERIAL PRIMARY KEY,
    ///  inputted_id VARCHAR(255) NOT NULL,
    ///  user_id BIGINT NOT NULL,
    ///  valid BOOLEAN DEFAULT FALSE,
    ///  created_at TIMESTAMP WITH TIME ZONE DEFAULT NULL,
    ///  last_accessed TIMESTAMP WITH TIME ZONE DEFAULT NULL,
    ///  expires_at TIMESTAMP WITH TIME ZONE DEFAULT NULL
    /// );
    /// "
    /// 
    /// </summary>
    class SessionManager {
    public:
        explicit SessionManager(Database& db);

        SessionManager(const SessionManager&) = delete;
        SessionManager& operator=(const SessionManager&) = delete;

        SessionManager(SessionManager&&) = delete;
        SessionManager& operator=(SessionManager&&) = delete;

        ~SessionManager() = default;

        // Session Creation
        
        /// <summary>
        /// 
        /// Creates a new session and returns the token
        /// that should be sent to the browser as a cookie.
        /// Insert it into sessions too. 
        /// 
        /// </summary>
        /// <param name="userId"></param>
        /// <param name="lifetime"></param>
        /// <returns>The token (id) generated</returns>
        std::string createSession(uint64_t userId, 
            std::chrono::seconds lifetime = std::chrono::hours(24));

        /// Insert an already-created session.
        
        /// <summary>
        /// 
        /// Inserts a previously created session
        /// into sessions. 
        /// 
        /// </summary>
        /// <param name="session"></param>
        void insertSession(const Session& session);

        // Authentication
        
        /// <summary>
        /// 
        /// Authenticated the session. 
        /// 
        /// Returns nullptr if:
        /// - session does not exist
        /// - session is invalid
        /// - session is expired
        /// 
        /// </summary>
        /// <param name="sessionId"></param>
        /// <returns>A session pointer if authenticated</returns>
        std::shared_ptr<Session> authenticate(const std::string& sessionId);

        /// <summary>
        /// 
        /// Authenticated the session. 
        /// 
        /// Returns nullptr if:
        /// - session does not exist
        /// - session is invalid
        /// - session is expired
        /// 
        /// </summary>
        /// <param name="sessionId"></param>
        /// <returns>A read only session pointer if authenticated</returns>
        const std::shared_ptr<Session> authenticate(const std::string& sessionId) const;

        // Lookup

        /// <summary>
        /// 
        /// Checks if sessions contains a Session with 
        /// a reference as sessionId. 
        /// 
        /// </summary>
        /// <param name="sessionId"></param>
        /// <returns>True if sessions has a valid session at sessionId</returns>
        [[nodiscard]] bool contains(const std::string& sessionId) const;

        /// <summary>
        /// 
        /// Gets a session by the sessionid. 
        /// 
        /// </summary>
        /// <param name="sessionId"></param>
        /// <returns>A session or nullopt depending if it is valid, or exists. </returns>
        [[nodiscard]] std::optional<Session> getSession(const std::string& sessionId) const;

        // Deletion / Logout

        /// <summary>
        /// 
        /// Invalidates a session by sessionId. 
        /// 
        /// </summary>
        /// <param name="sessionId"></param>
        /// <returns>If the session invalidation was a success</returns>
        bool invalidateSession(const std::string& sessionId);

        /// <summary>
        /// 
        /// Invalidates a session by userId. 
        /// 
        /// </summary>
        /// <param name="userId"></param>
        /// <returns>If the session invalidation was a success</returns>
        size_t invalidateUserSessions(uint64_t userId);

        /// <summary>
        /// 
        /// Removes a session from sessions. 
        /// 
        /// </summary>
        /// <param name="sessionId"></param>
        /// <returns>True if the removal was successful</returns>
        bool removeSession(const std::string& sessionId);

        // Cleanup

        /// <summary>
        /// 
        /// Removes all invalid/expired sessions. 
        /// 
        /// </summary>
        /// <returns>The number of sessions removed</returns>
        size_t cleanupExpiredSessions();

        /// <summary>
        /// 
        /// Removes all sessions. 
        /// 
        /// </summary>
        void clear();

        // Persistence

        /// <summary>
        /// 
        /// Load sessions from database.
        ///
        /// </summary>
        void load();

        /// <summary>
        /// 
        /// Save a specific session.
        ///
        /// </summary>
        /// <param name="session"></param>
        void save(const Session& session) const;

        /// <summary>
        /// 
        /// Save all sessions. Clears all 
        /// previous sessions from the table 
        /// first. This ensures that only
        /// the sessions here are saved. 
        /// 
        /// </summary>
        void saveAll() const;

        // Statistics

        /// <summary>
        /// 
        /// Gets the number of valid sessions. 
        /// 
        /// </summary>
        /// <returns>The number of valid sessions</returns>
        size_t sessionCount() const noexcept;

        static void testSessions();

    private:
        // Internal Helpers

        /// <summary>
        /// 
        /// Converts a number of random bytes into ASCII values.
        /// This allows for UTF-8 sequences out of random bytes. 
        /// 
        /// </summary>
        /// <param name="data"></param>
        /// <param name="length"></param>
        /// <returns>A string containing 32 ASCII characters</returns>
        static std::string _base64url_encode(const uint8_t* data, size_t length);

        /// <summary>
        /// 
        /// Generates random bytes then returns it in ASCII form. 
        /// 
        /// </summary>
        /// <returns>A random string of ASCII values</returns>
        static std::string _generate_session_id();

        bool _is_expired(const Session& session) const;

    private:
        Database& _db;

        mutable std::shared_mutex _mutex;

        std::unordered_map<std::string, std::shared_ptr<Session>> _sessions;
    };

} // namespace Auth