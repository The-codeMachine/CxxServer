#include <Router.hpp>

size_t Router::_method_index(HttpMethod method) {
	return static_cast<size_t>(method);
}

bool Router::_compare_routes(const Route& lhs, const Route& rhs) {
	return lhs.specificity() > rhs.specificity();
}

void Router::_add_route(HttpMethod method, const std::string& path, RouteHandler handler) {
	Route route(method, path, std::move(handler));
	_check_for_duplicate(route);

	auto& routes = _routes[_method_index(method)];
	routes.push_back(std::move(route));

	_sort_routes(method);
}

void Router::_sort_routes(HttpMethod method) {
	auto& routes = _routes[_method_index(method)];

	std::stable_sort(routes.begin(), routes.end(), Router::_compare_routes);
}

void Router::_check_for_duplicate(const Route& route) const {
	const auto& routes = _routes[_method_index(route.method())];

	for (const Route& exisiting : routes) {
		if (route == exisiting) {
			throw std::runtime_error("Duplicate route detected");
		}
	}
}

// Makes a new GET route in the Router
void Router::get(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Get, path, std::move(handler));
}

// Makes a new POST route in the Router
void Router::post(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Post, path, std::move(handler));
}

// Makes a new PUT route in the Router
void Router::put(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Put, path, std::move(handler));
}

// Makes a new PATCH route in the Router
void Router::patch(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Patch, path, std::move(handler));
}

// Makes a new REMOVE route in the Router
void Router::remove(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Delete, path, std::move(handler));
}

// Makes a new HEAD route in the Router
void Router::head(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Head, path, std::move(handler));
}

// Makes a new OPTIONS route in the Router
void Router::options(const std::string& path, RouteHandler handler) {
	_add_route(HttpMethod::Options, path, std::move(handler));
}

bool Router::dispatch(HttpMethod method, const std::string& path, Context& context) const {
	const auto& routes = _routes[_method_index(method)];

	for (const Route& route : routes) {
		std::unordered_map<std::string, std::string> params;

		if (!route.matches(path, params))
			continue;

		route._execute(context);

		return true;
	}

	return false;
}

Route* Router::find(HttpMethod method, const std::string& path) {
	auto& routes = _routes[_method_index(method)];

	for (Route& route : routes) {
		std::unordered_map<std::string, std::string> params;

		if (route.matches(path, params))
			return &route;
	}

	return nullptr;
}

void Router::testRouter() {
	std::cout << "Router test\n";

	{
		std::cout << "Router registration test\n";

		Router r;
		r.get("/users", [](Context&) {});
		r.get("/second/user", [](Context&) {});
		r.post("/index", [](Context&) {});
		r.put("/index", [](Context&) {});
		r.put("/put/test", [](Context&) {});
		r.head("/users/test", [](Context&) {});
		r.options("/cool/options", [](Context&) {});
		r.patch("/patching/test", [](Context&) {});
		r.remove("/delete/remove/test", [](Context&) {});
		
		for (size_t i = 0; i < r.METHOD_COUNT; ++i) {
			std::cout << "Routes size: " << r._routes[i].size() << "\n";
		}

		std::cout << "Router registration test success\n";
	} 
	
	{
		std::cout << "Router priority test\n";

		Router r;
		r.get("/users/:id", [](Context&) {});
		r.get("/users/cool_route", [](Context&) {});
		r.get("/users/very_specific_route", [](Context&) {});
		r.get("/users", [](Context&) {});

		const auto& routes = r._routes[r._method_index(HttpMethod::Get)];
		for (size_t i = 0; i < routes.size(); ++i) {
			std::cout << "Route path (" << i << "): " << routes[i].pattern() << "\n";
		}

		std::cout << "Router priority test success\n";
	}

	std::cout << "Router test success\n";
}