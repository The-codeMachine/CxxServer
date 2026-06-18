#pragma once

#include <Database.hpp>

#include <unordered_map>

/// <summary>
/// 
/// Handles the Session information for a user. It is a 
/// copyable, and moveable function. Operations include:
///  - Construction with and without a specified id
///  - Getting the userId
///  - Getting the userType
///  - Refreshing the cached values for userId and userType
/// 
/// This expects a table called users with an id, and an enum
/// value convertable to string called type. 
/// 
/// </summary>
class Session {
public:
	Session(unsigned long long userId, Database& db);

	Session& operator=(const Session& other);

	/// <summary>
	/// 
	/// Gets the user id. 
	/// 
	/// </summary>
	/// <returns>The user id.</returns>
	unsigned long long userId() const;

	/// <summary>
	/// 
	/// Returns the cached userType, or gets a new
	/// userType from the database. 
	/// 
	/// </summary>
	/// <returns>The userType for the userId</returns>
	std::string userType();

	/// <summary>
	/// 
	/// Refreshes the cached values. 
	/// 
	/// </summary>
	void refresh();

private:
	Database& _db;

	unsigned long long _user_id;
	std::string _user_type;

};

/// <summary>
/// 
/// The Session manager handles all of the sessions. 
/// It manages getting, and inserting sessions, as
/// well as deleting them. It is non-moveable, and
/// non-copyable. 
/// 
/// Each Session is represented by a char[32]
/// array to represent the Session itself, 
/// this allows for 256^32 or (1.15 x 10^77) 
/// combinations. 
/// 
/// Operations include:
///  - Construction
///  - New session (by id)
///  - Insert session
///  - Get a session reference, or a session read only copy
///  - Delete a session
///
/// </summary>
class SessionManager {
public:
	SessionManager(Database& db) : _db(db) {}

	SessionManager(const SessionManager&) = delete;
	SessionManager& operator=(const SessionManager&) = delete;

	SessionManager(SessionManager&& other) noexcept = delete;
	SessionManager& operator=(SessionManager&& other) noexcept = delete;

	void newSession(unsigned long long userId);
	void insertSession(const Session& session); 

	Session& getSession(const std::string& id);
	const Session& getSession(const std::string& id) const;

	void deleteSession(const std::string& id);

private:
	std::unordered_map<std::string, Session> _sessions;

	Database& _db;

};