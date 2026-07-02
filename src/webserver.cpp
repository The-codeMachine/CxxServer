#include <WebServer.hpp>

#include <Logger.hpp>

#include <iostream>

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
		LogManager::access()->error("An exception occurred in _handle_request: {}", e.what());

		res.status = 500;
		res.set_content("Internal Server Error", "text/plain");
	}
	catch (...) {
		LogManager::access()->critical("There was an unknown exception in _handle_request");

		res.status = 500;
		res.set_content("Intertnal Server Error", "text/plain");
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

void WebServer::testWebServer() {
	std::cout << "WebServer test\n";

	Database db("localhost", 5432, "test_admin_edusync", "c00l_p@$s", "edusynctestdb", 1);
	WebServer srv(db);

	srv.get("/", [](Context& ctx) {
		std::cout << "Got request from '/'\n";
		ctx.text(200, "Hello!");
	});

	srv.post("/hi", [](Context& ctx) {
		std::cout << "Got a post request from '/hi'\n";
		std::cout << "Context body: " << ctx.body() << "\n";
		ctx.text(200, "YK I just got this really pretty and amazing girl"
			" to like me and like she is really nice and pretty\n");
	});

	srv.get("/start/using/test/middleware/:test_param", [&srv](Context& ctx) {
		srv.use([](Context&, NextFunction next) {
			std::cout << "using really, really cool middleware\n";
			std::cout << "I just wanted to mention if this works\n";
			std::cout << "That would be soooo cool. It would also be\n";
			std::cout << "very efficient, can just insert a function and\n";
			std::cout << "it would just work\n";

			next();
		});

		std::cout << "Next request will start using middleware, yayyyy\n";
	});

	srv.get("/stop/server", [&srv](Context& ctx) {
		std::cout << "Stopping server based off request\n";
		srv.stop();
	});

	/*
	To test, go to your browser, and go to localhost:8080.
	Once there open dev tools, and go to console. Input:
	fetch('/hi', {
	  method: 'POST',
	  headers: {
		'Content-Type': 'application/json'
	  },
	  body: "really really important, and cool text, ohhhh yeah remind me to add that it isn't https yet, just http"
	})
	.then(response => response.text())
	.then(data => console.log('Success:', data))
	.catch(error => console.error('Error:', error));

	You should get "Success: YK I just got this really pretty and 
	amazing girl to like me and like she is really nice and pretty"

	As a success response. 
	*/

	srv.listen("0.0.0.0", 8080);

	std::cout << "WebServer test success\n";
}