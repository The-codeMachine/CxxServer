#include <Session.hpp>

#include <openssl/rand.h>

#include <iostream>

namespace Auth {

	std::string formatToGMT(const TimePoint& tm) {
		std::time_t time = std::chrono::system_clock::to_time_t(tm);

		std::tm gmt_tm;
#if defined(_WIN32)
		gmtime_s(&gmt_tm, &time);
#else
		gmtime_r(&time, &gmt_tm);
#endif
		
		std::ostringstream oss;
		oss << std::put_time(&gmt_tm, "%a, %d %b %Y %H:%M:%S GMT");

		return oss.str();
	}

	Session::Session(const std::string& sessionId, uint64_t userId, TimePoint expiresAt) :
		_session_id(sessionId), _user_id(userId), _expires_at(expiresAt) 
	{
		_created_at = std::chrono::system_clock::now();
		touch();
	}

	Session::Session(const std::string& sessionId, uint64_t userId,
		TimePoint createdAt, TimePoint lastAccessed,
		TimePoint expiresAt, bool valid) : _session_id(sessionId),
		_user_id(userId), _created_at(createdAt), _last_accessed(lastAccessed),
		_expires_at(expiresAt), _valid(valid) {}

	Session::~Session() {
		OPENSSL_cleanse(_session_id.data(), _session_id.size());
	}

	const std::string& Session::id() const noexcept {
		return _session_id;
	}

	uint64_t Session::userId() const noexcept {
		return _user_id;
	}

	TimePoint Session::createdAt() const noexcept {
		return _created_at;
	}

	TimePoint Session::lastAccessed() const noexcept {
		return _last_accessed;
	}

	TimePoint Session::expiresAt() const noexcept {
		return _expires_at;
	}

	bool Session::valid() const noexcept {
		return _valid;
	}

	bool Session::expired() const noexcept {
		return std::chrono::system_clock::now() >= _expires_at;
	}

	void Session::touch() {
		_last_accessed = std::chrono::system_clock::now();
	}

	void Session::invalidate() {
		touch();
		_valid = false;

		OPENSSL_cleanse(_session_id.data(), _session_id.size());
	}

	SessionManager::SessionManager(Database& db) : _db(db) {
		load();
	}

	SessionManager::~SessionManager() {
		saveAll();
	}

	std::string SessionManager::_base64url_encode(const uint8_t* data, size_t length) {
		static constexpr char alphabet[] =
			"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
			"abcdefghijklmnopqrstuvwxyz"
			"0123456789-_";

		std::string out;
		out.reserve(((length + 2) / 3) * 4);

		size_t i = 0;
		while (i + 3 <= length) {
			const std::uint32_t value =
				(static_cast<std::uint32_t>(data[i]) << 16) |
				(static_cast<std::uint32_t>(data[i + 1]) << 8) |
				static_cast<std::uint32_t>(data[i + 2]);

			out.push_back(alphabet[(value >> 18) & 0x3F]);
			out.push_back(alphabet[(value >> 12) & 0x3F]);
			out.push_back(alphabet[(value >> 6) & 0x3F]);
			out.push_back(alphabet[value & 0x3F]);

			i += 3;
		}

		const size_t remaining = length - i;

		if (remaining == 1) {
			const std::uint32_t value =
				static_cast<std::uint32_t>(data[i]) << 16;

			out.push_back(alphabet[(value >> 18) & 0x3F]);
			out.push_back(alphabet[(value >> 12) & 0x3F]);
		}
		else if (remaining == 2) {
			const std::uint32_t value =
				(static_cast<std::uint32_t>(data[i]) << 16) |
				(static_cast<std::uint32_t>(data[i + 1]) << 8);

			out.push_back(alphabet[(value >> 18) & 0x3F]);
			out.push_back(alphabet[(value >> 12) & 0x3F]);
			out.push_back(alphabet[(value >> 6) & 0x3F]);
		}

		return out;
	}

	std::string SessionManager::_generate_session_id() {
		std::array<uint8_t, 32> randomBytes{};

		if (RAND_bytes(randomBytes.data(), static_cast<int>(randomBytes.size())) != 1)
			throw std::runtime_error("OpenSSL RAND_bytes failed");

		return _base64url_encode(randomBytes.data(), randomBytes.size());
	}

	bool SessionManager::_is_expired(const Session& session) const {
		return session.expired();
	}

	std::string SessionManager::createSession(uint64_t userId, std::chrono::seconds lifetime) {
		std::string id = _generate_session_id();

		while (contains(id)) {
			id = _generate_session_id();
		}

		TimePoint now = std::chrono::system_clock::now();
		Session session(id, userId, now + lifetime);

		std::unique_lock lock(_mutex);

		_sessions[id] = std::make_shared<Session>(session);

		return id;
	}

	void SessionManager::insertSession(const Session& session) {
		std::unique_lock lock(_mutex);

		std::string id = session.id();
		if (_sessions.find(id) != _sessions.end())
			return;

		_sessions[id] = std::make_shared<Session>(session);
	}

	std::shared_ptr<Session> SessionManager::authenticate(const std::string& sessionId) {
		std::shared_lock lock(_mutex);

		auto it = _sessions.find(sessionId);
		if (it == _sessions.end()) 
			return nullptr;

		std::shared_ptr<Session> session = it->second;

		if (!session->valid() || session->expired())
			return nullptr;

		return session;
	}

	const std::shared_ptr<Session> SessionManager::authenticate(const std::string& sessionId) const {
		return const_cast<SessionManager*>(this)->authenticate(sessionId);
	}

	bool SessionManager::contains(const std::string& sessionId) const {
		std::shared_lock lock(_mutex);

		if (_sessions.find(sessionId) == _sessions.end())
			return false;

		return true;
	}

	std::optional<Session> SessionManager::getSession(const std::string& sessionId) const {
		std::shared_lock lock(_mutex);

		std::shared_ptr<Session> session = authenticate(sessionId);

		if (session == nullptr)
			return std::nullopt;

		return *session;
	}

	bool SessionManager::invalidateSession(const std::string& sessionId) {
		std::unique_lock lock(_mutex);
		
		auto it = _sessions.find(sessionId);
		if (it == _sessions.end())
			return false;

		it->second->invalidate();
		return true;
	}

	size_t SessionManager::invalidateUserSessions(uint64_t userId) {
		std::unique_lock lock(_mutex);

		size_t count = 0;

		for (auto it : _sessions) {
			if (it.second->userId() != userId)
				continue;

			it.second->invalidate();
			count++;
		}

		return count;
	}

	bool SessionManager::removeSession(const std::string& sessionId) {
		std::unique_lock lock(_mutex);

		// Avoid calling contains() while holding the lock to prevent
		// re-acquiring the mutex.
		auto it = _sessions.find(sessionId);
		if (it == _sessions.end())
			return false;

		_sessions.erase(it);
		return true;
	}

	size_t SessionManager::cleanupExpiredSessions() {
		std::unique_lock lock(_mutex);

		size_t count = 0;

		// Collect ids to remove first to avoid modifying the map while
		// iterating and to avoid re-locking the mutex via removeSession.
		std::vector<std::string> toRemove;
		toRemove.reserve(_sessions.size());

		for (const auto& entry : _sessions) {
			if (entry.second->expired() || !entry.second->valid())
				toRemove.push_back(entry.first);
		}

		for (const auto& id : toRemove) {
			auto it = _sessions.find(id);
			if (it != _sessions.end()) {
				_sessions.erase(it);
				count++;
			}
		}

		return count;
	}

	void SessionManager::clear() {
		std::unique_lock lock(_mutex);

		_sessions.clear();
	}

	size_t SessionManager::sessionCount() const noexcept {
		std::shared_lock lock(_mutex);

		return _sessions.size();
	}

	void SessionManager::load() {
		DBResult res = _db.query("SELECT "
			"primary_id, "
			"inputted_id, "
			"user_id, "
			"valid, "
			"EXTRACT(EPOCH FROM created_at)::BIGINT      AS created_at, "
			"EXTRACT(EPOCH FROM last_accessed)::BIGINT   AS last_accessed, "
			"EXTRACT(EPOCH FROM expires_at)::BIGINT      AS expires_at "
			"FROM sessions;");

		size_t size = res.size();
		std::cout << size << "\n\n";
		for (size_t i = 0; i < size; ++i) {
			std::cout << i << "\n";
			
			DBRow r = res[i];

			// converts the session creation and expiration dates into TimePoints from uint64_t
			TimePoint tC = std::chrono::system_clock::time_point(std::chrono::seconds(r.get<uint64_t>(4)));
			TimePoint tL = std::chrono::system_clock::time_point(std::chrono::seconds(r.get<uint64_t>(5)));
			TimePoint tE = std::chrono::system_clock::time_point(std::chrono::seconds(r.get<uint64_t>(6)));

			std::cout << r.get<std::string>(1) << "\n";
			std::cout << r.get<uint64_t>(2) << "\n";
			std::cout << tC << "\n";
			std::cout << tL << "\n";
			std::cout << tE << "\n";
			std::cout << r.get<bool>(3) << "\n";

			Session session(r.get<std::string>(1), r.get<uint64_t>(2), tC, tL, tE, r.get<bool>(3));
			insertSession(session);
		}
	}

	void SessionManager::save(const Session& session) const {
		std::shared_lock lock(_mutex);

		uint64_t tC = std::chrono::duration_cast<std::chrono::seconds>(session.createdAt().time_since_epoch()).count();
		uint64_t tL = std::chrono::duration_cast<std::chrono::seconds>(session.lastAccessed().time_since_epoch()).count();
		uint64_t tE = std::chrono::duration_cast<std::chrono::seconds>(session.expiresAt().time_since_epoch()).count();

		_db.execute("INSERT INTO sessions (inputted_id, user_id, valid, created_at, last_accessed, expires_at) VALUES"
			"($1, $2, $3, to_timestamp($4::bigint), to_timestamp($5::bigint), to_timestamp($6::bigint));",
			session.id(), session.userId(), session.valid(), tC, tL, tE);
	}

	void SessionManager::saveAll() const {
		std::shared_lock lock(_mutex);

		_db.execute("TRUNCATE TABLE sessions RESTART IDENTITY");

		for (auto it : _sessions) {
			save(*it.second);
		}
	}

	void SessionManager::testSessions() {
		std::cout << "Session test\n";

		try {
			Database db("localhost", 5432, "test_admin_edusync", "c00l_p@$s", "edusynctestdb", 1);
			SessionManager mng(db);

			auto id = mng.createSession(1);
			auto session = mng.authenticate(id);

			std::cout << "Session id: " << id << "\n";
			std::cout << "Session user_id: " << std::to_string(session->userId()) << "\n\n";

			mng.saveAll();
			mng.clear();

			std::cout << "Cleared sessions\n\n";

			mng.load();

			auto s = mng.authenticate(id);
			std::cout << "Loaded Session id: " << id << "\n";
			std::cout << "Loaded Session user_id: " << std::to_string(session->userId()) << "\n";
		}
		catch (const std::exception& e) {
			std::cout << "Error occurred: " << e.what() << "\n";
		}

		std::cout << "Session test success\n";
	}

} // namespace Auth