#include <Context.hpp>

Context::Context(const httplib::Request& req, httplib::Response& res,
	Database& db, Auth::SessionManager& mng) : _request(req), _response(res),
	_db(db), _manager(mng) { }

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
	return header(name);
}

std::optional<std::string> Context::query(std::string_view name) const {
	if (_request.has_param(std::string(name)))
		return _request.get_param_value(std::string(name));

	return std::nullopt;
}

std::optional<std::string> Context::param(std::string_view name) const {
	return query(name);
}

const std::string& Context::body() const {
	return _request.body;
}

nlohmann::json Context::jsonBody() const {
	return nlohmann::json(body());
}