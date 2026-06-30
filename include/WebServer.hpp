#pragma once

#include <Session.hpp>
#include <Router.hpp>

#include <httplib.h>

using NextFunction = std::function<void()>;
using Middleware = std::function<void(Context&, NextFunction)>;

/// <summary>
/// 
/// This is the main class of Cxx-Server. It 
/// owns everything, including:
///  - Router
///  - SessionManager
///  - The actual httplib server
/// 
/// This class will:
///  - Register HTTP methods
///  - Receive requests 
///  - Create the context
///  - Run middleware
///  - Call the router
///  - Send the response
/// 
/// To be mentioned, despite our architecture supporting
/// the HEAD method, it is not currently implemented
/// inside WebServer since there is no integrated method
/// within Httplib. We are working on adding it, though.
/// We encourage you to simply use the GET method instead.
/// 
/// To get the URL parameters from the Context please use
/// Context::param to get it. It will function properly, 
/// and is passed through the RouteHandler object. 
/// 
/// </summary>
class WebServer {
public:
	explicit WebServer(Database& db);

	/// <summary>
	/// 
	/// Makes the server start listening
	/// at the host, and port specified. 
	/// 
	/// </summary>
	/// <param name="host"></param>
	/// <param name="port"></param>
	void listen(const std::string& host, uint16_t port);

	/// <summary>
	/// 
	/// Stops the server from running. 
	/// 
	/// </summary>
	void stop();

	/// <summary>
	/// 
	/// Checks whether the server is running.
	/// 
	/// </summary>
	/// <returns>True if the server is running</returns>
	bool isRunning() const noexcept;

	// Makes a new GET route
	void get(const std::string& path, RouteHandler handler);

	// Makes a new GET route
	void post(const std::string& path, RouteHandler handler);

	// Makes a new GET route
	void put(const std::string& path, RouteHandler handler);

	// Makes a new GET route
	void patch(const std::string& path, RouteHandler handler);

	// Makes a new GET route
	void remove(const std::string& path, RouteHandler handler);

	// Makes a new GET route
	void head(const std::string& path, RouteHandler handler);

	// Makes a new GET route
	void options(const std::string& path, RouteHandler handler);

	/// <summary>
	/// 
	/// Makes the server use that specific middleware for
	/// every request. Will be done in the order added to
	/// the WebServer (executes in chronological order)
	/// 
	/// </summary>
	/// <param name="middleware"></param>
	void use(Middleware middleware);

	/// <summary>
	/// 
	/// Returns a reference to the route. 
	/// 
	/// </summary>
	/// <returns>A router reference</returns>
	[[nodiscard]] Router& router();
	
	/// <summary>
	/// 
	/// Returns the reference to the session manager. 
	/// 
	/// </summary>
	/// <returns>Session manager reference</returns>
	[[nodiscard]] Auth::SessionManager& sessions();

	/// <summary>
	/// 
	/// Returns a reference to the database. Might
	/// be removed soon because it is unnecessary. 
	/// 
	/// </summary>
	/// <returns>The database reference</returns>
	[[nodiscard]] Database& db();

	/// <summary>
	/// 
	/// Very basic test of the webserver
	/// 
	/// </summary>
	static void testWebServer();

private:
	/// <summary>
	/// 
	/// Executes a route handler. It also handles
	/// executing all of the middleware before
	/// handling the route handler. 
	/// 
	/// </summary>
	/// <param name="index"></param>
	/// <param name="ctx"></param>
	/// <param name="handler"></param>
	void _execute(size_t index, Context& ctx, RouteHandler handler);

	/// <summary>
	/// 
	/// Handles a request from the server. Runs all the 
	/// middleware first (in order of the vector), and
	/// then exectues the route. 
	/// 
	/// </summary>
	/// <param name="method"></param>
	/// <param name="req"></param>
	/// <param name="res"></param>
	void _handle_request(HttpMethod method, const httplib::Request& req, httplib::Response& res);

private:
	httplib::Server _srv;

	std::vector<Middleware> _middleware;

	Router _router;
	Auth::SessionManager _mng;
	Database& _db;
};