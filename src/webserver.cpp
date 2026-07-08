#include <WebServer.hpp>

#include <Logger.hpp>

#include <thread>
#include <chrono>

WebServer::WebServer(Database& db)
    : _db(db), _mng(_db) {

	_srv.Get(R"(.*)", [this](const httplib::Request& req, httplib::Response& res) {
		_handle_request(HttpMethod::Get, req, res);
	});

	_srv.Post(R"(.*)", [this](const httplib::Request& req, httplib::Response& res) {
		_handle_request(HttpMethod::Post, req, res);
	});

	_srv.Put(R"(.*)", [this](const httplib::Request& req, httplib::Response& res) {
		_handle_request(HttpMethod::Put, req, res);
	});

	_srv.Patch(R"(.*)", [this](const httplib::Request& req, httplib::Response& res) {
		_handle_request(HttpMethod::Patch, req, res);
	});

	_srv.Delete(R"(.*)", [this](const httplib::Request& req, httplib::Response& res) {
		_handle_request(HttpMethod::Delete, req, res);
	});

	_srv.Options(R"(.*)", [this](const httplib::Request& req, httplib::Response& res) {
		_handle_request(HttpMethod::Options, req, res);
	});
}

WebServer::~WebServer() {
	// Ensure server is not running before destruction. _srv is a member; stopping it here
	// prevents callbacks from running after other members have been destroyed.
	try {
		if (_srv.is_running()) {
			_srv.stop();
			// Give the server a short moment to unwind any running handlers.
			std::this_thread::sleep_for(std::chrono::milliseconds(50));
		}
	}
	catch (...) {
		// Suppress all exceptions in destructor
	}
}

void WebServer::_execute(size_t index, Context& ctx, RouteHandler handler) {
	if (index == _middleware.size()) {
		handler(ctx);
		return;
	}

	_middleware[index](ctx, [this, index, &ctx, handler]() {
		_execute(index + 1, ctx, handler);
		});
}

void WebServer::_handle_request(HttpMethod method, 
	const httplib::Request& req, httplib::Response& res) {
	try {
		Context ctx(req, res, &_db, _mng);

		Route* route = _router.find(method, req.path);
		if (!route) {
			ctx.text(404, "Not found");
			return;
		}

		_execute(0, ctx, route->handler());
	}
	catch (const std::exception& e) {
		LogManager::access().error("An exception occurred in _handle_request: {}", e.what());

		res.status = 500;
		res.set_content("Internal Server Error", "text/plain");
	}
	catch (...) {
		LogManager::access().critical("There was an unknown exception in _handle_request");

		res.status = 500;
		res.set_content("Internal Server Error", "text/plain");
	}
}

void WebServer::listen(const std::string& host, uint16_t port) {
	_srv.listen(host, port);
}

void WebServer::stop() {
	_srv.stop();
}

bool WebServer::isRunning() const noexcept {
	return _srv.is_running();
}

void WebServer::get(const std::string& path, RouteHandler handler) {
	_router.get(path, handler);
}

void WebServer::post(const std::string& path, RouteHandler handler) {
	_router.post(path, handler);
}

void WebServer::put(const std::string& path, RouteHandler handler) {
	_router.put(path, handler);
}

void WebServer::patch(const std::string& path, RouteHandler handler) {
	_router.patch(path, handler);
}

void WebServer::remove(const std::string& path, RouteHandler handler) {
	_router.remove(path, handler);
}

void WebServer::head(const std::string& path, RouteHandler handler) {
	_router.head(path, handler);
}

void WebServer::options(const std::string& path, RouteHandler handler) {
	_router.options(path, handler);
}

void WebServer::use(Middleware middleware) {
	_middleware.push_back(middleware);
}

Router& WebServer::router() {
	return _router;
}

Auth::SessionManager& WebServer::sessions() {
	return _mng;
}

Database& WebServer::db() {
	return _db;
}