#include <Session.hpp>

#include <stdexcept>
#include <array>

#include <openssl/rand.h>

static inline void _generate_random_bytes(std::array<char, 32>& bytes) {
	if (RAND_bytes(reinterpret_cast<unsigned char*>(bytes.data()), bytes.size()) != 1) {
		throw std::runtime_error("Failed to generate random bytes");
	}
}

Session::Session(unsigned long long userId, Database& db) : _db(db), _user_id(userId) {}

Session& Session::operator=(const Session& other) {
    if (this == &other) return *this;
    // keep _db reference intact; copy only assignable members
    _user_id = other._user_id;
    _user_type = other._user_type;
    return *this;
}

unsigned long long Session::userId() const {
	return _user_id;
}

std::string Session::userType() {
	if (_user_type.empty()) {
		refresh();
	}
	
	return _user_type;
}

void Session::refresh() {
	DBResult res = _db.query("SELECT type FROM users WHERE id = $1", _user_id);
	_user_type = res[0].get<std::string>(0);
}

void SessionManager::newSession(unsigned long long userId) {
	std::array<char, 32> bytes; 
	_generate_random_bytes(bytes);

	// construct string directly from bytes (may contain nulls)
	std::string out(bytes.data(), bytes.size());

	_sessions.emplace(std::move(out), Session(userId, _db));
}

void SessionManager::insertSession(const Session& session) {
	std::array<char, 32> bytes;
	_generate_random_bytes(bytes);

	std::string out(bytes.data(), bytes.size());

	_sessions.emplace(std::move(out), session);
}

Session& SessionManager::getSession(const std::string& id) {
	auto it = _sessions.find(id);

	if (it == _sessions.end()) {
		throw std::runtime_error("Failed to find session at index");
	}
	
	return it->second;
}

const Session& SessionManager::getSession(const std::string& id) const {
	auto it = _sessions.find(id);

	if (it == _sessions.end()) {
		throw std::runtime_error("Failed to find session at index");
	}

	return it->second;
}

void SessionManager::deleteSession(const std::string& id) {
	_sessions.erase(id);
}