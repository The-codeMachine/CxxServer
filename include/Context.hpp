#pragma once

#include <CookieOptions.hpp>

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <unordered_map>

constexpr const char* SESSION_COOKIE_NAME = "session_id";

/// <summary>
/// 
/// This is the object passed through ever route handler,
/// and middleware function. It handles the httplib::Request
/// and response objects. It allows for Json parsing, and 
/// getting. It holds locals, and request ids for easy logging
/// and tracking. It gives middleware the ability to 
/// communicate with each other through the locals variables. 
/// Operations include:
///  - Construction
///  - Getting (method, path, header, cookie, query, etc.)
///  - Sending data (json, text, html, or redirect)
///  - Setting (header, cookie)
///  - Clearing a cookie
///  - Getting the database reference
///  - Getting/Setting/Destroying a session
///  - Checking if they have responded yet
///  - Getting the Request id
///  - Inserting/Getting a value from locals
/// 
/// When context constructs the session from the Cookie it 
/// assumes there is a cookie called session_id. 
/// 
/// </summary>
class Context {
public:
	Context(const httplib::Request& req, httplib::Response& res, 
		Database* db, Auth::SessionManager& mng);

	/// <summary>
	/// 
	/// Gets the method of the context. 
	/// 
	/// </summary>
	/// <returns>The context's method</returns>
	[[nodiscard]] const std::string& method() const;

	/// <summary>
	/// 
	/// Gets the path of the context. 
	/// 
	/// </summary>
	/// <returns>The context's path</returns>
	[[nodiscard]] const std::string& path() const;

	/// <summary>
	/// 
	/// Gets the ipAddress of the request. 
	/// 
	/// </summary>
	/// <returns>The ipAddress of the request</returns>
	[[nodiscard]] const std::string& ipAddress() const;

	/// <summary>
	/// 
	/// Gets the status of the response. 
	/// 
	/// </summary>
	/// <returns>The status of the response</returns>
	[[nodiscard]] int status() const noexcept;

	/// <summary>
	/// 
	/// Gets a header of the context. 
	/// Returns null if there is no header
	/// with that name. 
	/// 
	/// </summary>
	/// <param name="name"></param>
	/// <returns>A header of the context</returns>
	[[nodiscard]] std::optional<std::string> header(const std::string& name) const;

	/// <summary>
	/// 
	/// Gets a cookie of the context. 
	/// Returns null if there is no cookie
	/// with that name. 
	/// 
	/// </summary>
	/// <param name="name"></param>
	/// <returns>A cookie of the context</returns>
	[[nodiscard]] std::optional<std::string> cookie(const std::string& name) const;

	/// <summary>
	/// 
	/// Gets a query of the context. 
	/// Returns null if there is no query
	/// with that name. 
	/// 
	/// </summary>
	/// <param name="name"></param>
	/// <returns>A query of the context</returns>
	[[nodiscard]] std::optional<std::string> query(const std::string& name) const;

	/// <summary>
	/// 
	/// Gets a param of the context. 
	/// Returns null if there is no param
	/// with that name. 
	/// 
	/// </summary>
	/// <param name="name"></param>
	/// <returns>A param of the context</returns>
	[[nodiscard]] std::optional<std::string> param(const std::string& name) const;

	/// <summary>
	/// 
	/// Gets the body as a string. 
	/// 
	/// </summary>
	/// <returns>The context's body as a string</returns>
	[[nodiscard]] const std::string& body() const;

	/// <summary>
	/// 
	/// Gets the body as JSON. 
	/// 
	/// </summary>
	/// <returns>The context's body as JSON</returns>
	[[nodiscard]] nlohmann::json jsonBody() const;

	/// <summary>
	/// 
	/// Sends JSON to the client. 
	/// 
	/// </summary>
	/// <param name="statusCode"></param>
	/// <param name="body"></param>
	void json(int statusCode, const nlohmann::json& body);

	/// <summary>
	/// 
	/// Sends text to the client. 
	/// 
	/// </summary>
	/// <param name="statusCode"></param>
	/// <param name="body"></param>
	void text(int statusCode, const std::string& body);

	/// <summary>
	/// 
	/// Sends HTML to the client. 
	/// 
	/// </summary>
	/// <param name="statusCode"></param>
	/// <param name="body"></param>
	void html(int statusCode, const std::string& body);

	/// <summary>
	/// 
	/// Redirects the client. 
	/// 
	/// </summary>
	/// <param name="statusCode"></param>
	/// <param name="body"></param>
	void redirect(const std::string& location, int statusCode = 302);

	/// <summary>
	/// 
	/// Sets a header for the context. 
	/// 
	/// </summary>
	/// <param name="name"></param>
	/// <param name="value"></param>
	void setHeader(const std::string& name, const std::string& value);

	/// <summary>
	/// 
	/// Sets a cookie for the header. 
	/// 
	/// </summary>
	/// <param name="cookie"></param>
	void setCookie(const CookieOptions& cookie);

	/// <summary>
	/// 
	/// Clears a cookie from context. 
	/// 
	/// </summary>
	/// <param name="name"></param>
	void clearCookie(const std::string& name);

	/// <summary>
	/// 
	/// Gets the database reference. 
	/// 
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] Database& db() noexcept;

	/// <summary>
	/// 
	/// Gets a constant reference to the Session
	/// Manager. 
	/// 
	/// </summary>
	/// <returns>A constant reference to the manager</returns>
	[[nodiscard]] const Auth::SessionManager& mng() const noexcept;

	/// <summary>
	/// 
	/// Gets the session of the context. 
	/// 
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] std::shared_ptr<Auth::Session> session() const;

	/// <summary>
	/// 
	/// Sets the session for the context. Clears
	/// the old session first. 
	/// 
	/// </summary>
	/// <param name="session"></param>
	void setSession(std::shared_ptr<Auth::Session> session);

	/// <summary>
	/// 
	/// Destroys the session within the context. 
	/// 
	/// </summary>
	void destroySession();

	/// <summary>
	/// 
	/// Gets whether Context has responded or not. 
	/// 
	/// </summary>
	/// <returns>Whether Context has responded or not</returns>
	[[nodiscard]] bool responded() const noexcept;

	/// <summary>
	/// 
	/// Gets the request id of this RequestContext. 
	/// 
	/// </summary>
	/// <returns>The request id</returns>
	[[nodiscard]] uint64_t requestId() const noexcept;

	/// <summary>
	/// 
	/// Gets the Context's userId. 
	/// 
	/// </summary>
	/// <returns>The userId of the context</returns>
	[[nodiscard]] uint64_t userId() const;

	/// <summary>
	/// 
	/// Gets a value from the locals table. If it
	/// cannot be found within the table, it will 
	/// throw an exception. 
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="key"></param>
	/// <returns>The resulted as T</returns>
	template<typename T>
	[[nodiscard]] T local(const std::string& key) const {
		auto it = _locals.find(key);
		if (it == _locals.end())
			throw std::runtime_error("The key: " + key + " does not exist in locals currently");

		return it->second;
	}

	/// <summary>
	/// 
	/// Inserts a value into the locals. Will insert
	/// no matter what, if there is already a value
	/// there, or not. 
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="key"></param>
	/// <param name="value"></param>
	template<typename T> 
	void insert(const std::string& key, T value) {
		_locals[key] = value;
	}

private:
	/// <summary>
	/// 
	/// Generates the next valid request id.
	/// 
	/// </summary>
	/// <returns>A valid request id for use</returns>
	static uint64_t _next_id();

	/// <summary>
	/// 
	/// Parses the cookie header (name=value;name=value). Into
	/// an unordered_map (string, string) organized by name
	/// value. 
	/// 
	/// </summary>
	/// <param name="cookies"></param>
	/// <returns>An unordered_map organized by name value</returns>
	[[nodiscard]] static std::unordered_map<std::string, std::string>
		_parse_cookies(const std::string& cookies);

	/// <summary>
	/// 
	/// Formats a cookie's options into a string that can be set
	/// for the header inside the Context. 
	/// 
	/// </summary>
	/// <param name="cookie"></param>
	/// <returns>A string representing the cookie's options</returns>
	static std::string _format_cookie(const CookieOptions& cookie);
	
	/// <summary>
	/// 
	/// Sets the content, and status code for the response object.
	/// It also makes sure _responded is not true, and sets it
	/// true after. 
	/// 
	/// </summary>
	/// <param name="statusCode"></param>
	/// <param name="body"></param>
	/// <param name="content_type"></param>
	void _set_content(int statusCode, const std::string& body, const std::string& content_type);

private:
	const httplib::Request& _request;
	httplib::Response& _response;

	Database* _db = nullptr;
	Auth::SessionManager& _manager;

	std::shared_ptr<Auth::Session> _session;
	bool _responded = false;

	uint64_t _request_id;
	std::unordered_map<std::string, std::any> _locals;

};