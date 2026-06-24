#include <Context.hpp>

#include <sstream>

Context::Context(const httplib::Request& req, httplib::Response& res,
	Database& db, Auth::SessionManager& mng) : _request(req), _response(res),
	_db(db), _manager(mng) { }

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

std::optional<std::string> Context::header(std::string_view name) const {
	if (_request.has_header(std::string(name)))
		return _request.get_header_value(std::string(name));

	return std::nullopt;
}

std::optional<std::string> Context::cookie(std::string_view name) const {
	std::optional<std::string> cookies = header("Cookie");
	if (!cookies.has_value())
		return std::nullopt;

	auto map = _parse_cookies(cookies.value());
	if (map.count(std::string(name)) == 0)
		return std::nullopt;

	return map[std::string(name)];
}

std::optional<std::string> Context::query(std::string_view name) const {
	if (_request.has_param(std::string(name)))
		return _request.get_param_value(std::string(name));

	return std::nullopt;
}

std::optional<std::string> Context::param(std::string_view name) const {
	auto it = _request.path_params.find(std::string(name));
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

void Context::text(int statusCode, std::string_view body) {
	_set_content(statusCode, std::string(body), "text/plain");
}

void Context::html(int statusCode, std::string_view body) {
	_set_content(statusCode, std::string(body), "text/html");
}

void Context::redirect(std::string_view location, int statusCode) {
	if (_responded)
		throw std::logic_error("Response has already been prepared");

	_response.set_redirect(std::string(location), statusCode);
}