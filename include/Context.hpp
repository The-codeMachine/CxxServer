#pragma once

#include <CookieOptions.hpp>

#include <httplib.h>
#include <nlohmann/json.hpp>

/// <summary>
/// 
/// This is the object passed through ever route handler,
/// and middleware function. It handles the httplib::Request
/// and response objects. It allows for Json parsing, and 
/// getting. Operations include:
///  - Construction
///  - Getting (method, path, header, cookie, query, etc.)
///  - Sending data (json, text, html, or redirect)
///  - Setting (header, cookie)
///  - Clearing a cookie
///  - Getting the database reference
///  - Getting/Setting/Destroying a session
///  - Checking if they have responded yet
/// 
/// </summary>
class Context {
	Context(const httplib::Request& req, httplib::Response& res, 
		Database& db, Auth::SessionManager& mng);

	[[nodiscard]] const std::string& method() const;
	[[nodiscard]] const std::string& path() const;

	[[nodiscard]] std::optional<std::string> header(std::string_view name) const;
	[[nodiscard]] std::optional<std::string> cookie(std::string_view name) const;
	[[nodiscard]] std::optional<std::string> query(std::string_view name) const;
	[[nodiscard]] std::optional<std::string> param(std::string_view name) const;

	[[nodiscard]] const std::string& body() const;
	[[nodiscard]] nlohmann::json jsonBody() const;

	void json(int statusCode, const nlohmann::json& body);
	void text(int statusCode, std::string_view body);
	void html(int statusCode, std::string_view body);
	void redirect(std::string_view location, int statusCode = 302);

	void setHeader(std::string_view name, std::string_view value);
	void setCookie(const CookieOptions& cookie);
	void clearCookie(std::string_view name);

	[[nodiscard]] Database& db() noexcept;

	[[nodiscard]] std::shared_ptr<Auth::Session> session() const;
	void setSession(std::shared_ptr<Auth::Session> session);
	void destroySession();

	[[nodiscard]] bool responded() const noexcept;

private:
	const httplib::Request& _request;
	httplib::Response& _response;

	Database& _db;
	Auth::SessionManager& _manager;

	std::unordered_map<std::string, std::string> _route_params;

	std::shared_ptr<Auth::Session> _session;
	bool _sent = false;

};