#pragma once

#include <Database.hpp>
#include <Session.hpp>

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <memory>
#include <string>
#include <unordered_map>

class Context {
public:
	Context(httplib::Request& req, httplib::Response& res, Database* database);

	// Request/Response

	const httplib::Request& request() const noexcept;
	httplib::Request& request() noexcept;

	const httplib::Response& response() const noexcept;
	httplib::Response& response() noexcept;

	// Param

	bool hasParam(const std::string& name) const;

	std::string param(const std::string& name) const;

	template<typename T>
	T param(const std::string& name) const {

	}

	// Query 

	bool hasQuery(const std::string& name) const;

	std::string query(const std::string& name) const;

	template<typename T>
	T query(const std::string& name) const {

	}

	template<typename T>
	T query(const std::string& name, const T& defaultValue) const {

	}

	// Headers 
	
	bool hasHeader(const std::string& name) const;

	std::string header(const std::string& name) const;

	// Cookies

	bool hasCookie(const std::string& name) const;

	std::string cookie(const std::string& name) const;

	void setCookie(const std::string& name, const std::string& value);

	// Body

	const std::string& body() const noexcept;
	
	nlohmann::json jsonBody() const;

	// Responses

	void text(const std::string& content, int status = 200);
	void html(const std::string& content, int status = 200);
	void json(const nlohmann::json& content, int status = 200);
	void redirect(const std::string& content, int status = 302);

	void status(int code);

	// Session

	Session& session();

	// Database

	Database& db();

private:
	httplib::Request* _request;
	httplib::Response* _response;

	Database* _database;

	std::unordered_map<std::string, std::string> _params;

};