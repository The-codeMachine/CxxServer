#include <Context.hpp>

#include <sstream>

Context::Context(const httplib::Request& req, httplib::Response& res,
	Database* db, Auth::SessionManager& mng) : _request(req), _response(res),
	_db(db), _manager(mng), _request_id(_next_id()) {
	if (db == nullptr)
		throw std::runtime_error("Database is null");
}

uint64_t Context::_next_id() {
	static std::atomic<uint64_t> nextId = 1;
	return nextId.fetch_add(1, std::memory_order_relaxed);
}

std::unordered_map<std::string, std::string> 
	Context::_parse_cookies(const std::string& cookies) {
	std::unordered_map<std::string, std::string> out;

	// Splits into individual 'name=value' tokens by ';'

	std::stringstream ss(cookies);
	std::string pair;
	while (std::getline(ss, pair, ';')) {
		if (pair.empty())
			continue;

		// Splits into name / value pairs by '='

		std::stringstream pairSS(pair);
		std::string key;
		std::string value;
		if (std::getline(pairSS, key, '=') && std::getline(pairSS, value)) {
			out[key] = value;
		}
	}

	return out;
}

void Context::_set_content(int statusCode, const std::string& body, const std::string& content_type) {
	if (_responded)
		throw std::logic_error("Response has already been prepared");

	_response.status = statusCode;
	_response.set_content(body, content_type);
	_responded = true;
}

const std::string& Context::method() const {
	return _request.method;
}

const std::string& Context::path() const {
	return _request.path;
}

const std::string& Context::ipAddress() const {
	return _request.remote_addr;
}

int Context::status() const noexcept {
	return _response.status;
}

std::optional<std::string> Context::header(const std::string& name) const {
	if (_request.has_header(name))
		return _request.get_header_value(name);

	return std::nullopt;
}

std::optional<std::string> Context::cookie(const std::string& name) const {
	std::optional<std::string> cookies = header("Cookie");
	if (!cookies.has_value())
		return std::nullopt;

	auto map = _parse_cookies(cookies.value());
	if (map.count(name) == 0)
		return std::nullopt;

	return map[name];
}

std::optional<std::string> Context::query(const std::string& name) const {
	if (_request.has_param(name))
		return _request.get_param_value(name);

	return std::nullopt;
}

std::optional<std::string> Context::param(const std::string& name) const {
	auto it = _request.path_params.find(name);
	if (it == _request.path_params.end())
		return std::nullopt;

	return it->second;
}

const std::string& Context::body() const {
	return _request.body;
}

nlohmann::json Context::jsonBody() const {
	return nlohmann::json(body());
}

void Context::json(int statusCode, const nlohmann::json& body) {
	_set_content(statusCode, body.dump(), "application/json");
}

void Context::text(int statusCode, const std::string& body) {
	_set_content(statusCode, body, "text/plain");
}

void Context::html(int statusCode, const std::string& body) {
	_set_content(statusCode, body, "text/html");
}

void Context::redirect(const std::string& location, int statusCode) {
	if (_responded)
		throw std::logic_error("Response has already been prepared");

	_response.set_redirect(location, statusCode);
}

void Context::setHeader(const std::string& name, const std::string& body) {
	_response.set_header(name, body);
}

void Context::setCookie(const CookieOptions& cookie) {
	if (cookie.path() != _request.path || cookie.domain() != header("Host"))
		return;
	
	std::string cookiesS;
	cookiesS += cookie.name() + "=" + cookie.value();

	if (cookie.secure())
		cookiesS += "; Secure";

	if (cookie.httpOnly())
		cookiesS += "; HttpOnly";

	switch (cookie.sameSite()) {
	case SameSite::None: 
		cookiesS += "; SameSite=None";
		break;
	case SameSite::Lax:
		cookiesS += "; SameSite=Lax";
		break;
	case SameSite::Strict:
		cookiesS += "; SameSite=Strict";
		break;
	}

	auto expiration = cookie.expiresAt();
	if (expiration.has_value())
		cookiesS += "; Expires=" + Auth::formatToGMT(expiration.value());

	auto maxAge = cookie.maxAge();
	if (maxAge.has_value())
		cookiesS += "; MaxAge=" + maxAge.value().count();
	
	setHeader("Set-Cookie", cookiesS);
}

void Context::clearCookie(const std::string& name) {
	CookieOptions cookie(name, "");
	
	setCookie(cookie);
}

Database& Context::db() noexcept {
	return *_db;
}

const Auth::SessionManager& Context::mng() const noexcept {
	return _manager;
}

std::shared_ptr<Auth::Session> Context::session() const {
	return _session;
}

void Context::setSession(std::shared_ptr<Auth::Session> session) {
	destroySession();

	_session = session;
}

void Context::destroySession() {
	if (!_session)
		return;

	_manager.invalidateSession(_session->id());

	clearCookie("session");
	_session.reset();
}

bool Context::responded() const noexcept {
	return _responded;
}

uint64_t Context::requestId() const noexcept {
	return _request_id;
}

uint64_t Context::userId() const {
	if (_session == nullptr)
		throw std::runtime_error("Session is invalid (null)");

	return _session->userId();
}