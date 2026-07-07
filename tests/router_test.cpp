#include <Router.hpp>

#include <cassert>
#include <iostream>

int main() {
    std::cout << "Router tests\n";

    {
        std::cout << "Registration test\n";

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

        assert(r.find(HttpMethod::Get, "/users") != nullptr);
        assert(r.find(HttpMethod::Get, "/second/user") != nullptr);
        assert(r.find(HttpMethod::Post, "/index") != nullptr);
        assert(r.find(HttpMethod::Put, "/index") != nullptr);
        assert(r.find(HttpMethod::Put, "/put/test") != nullptr);
        assert(r.find(HttpMethod::Head, "/users/test") != nullptr);
        assert(r.find(HttpMethod::Options, "/cool/options") != nullptr);
        assert(r.find(HttpMethod::Patch, "/patching/test") != nullptr);
        assert(r.find(HttpMethod::Delete, "/delete/remove/test") != nullptr);

        assert(r.find(HttpMethod::Post, "/users") == nullptr);

        assert(r.find(HttpMethod::Get, "/does/not/exist") == nullptr);

        std::cout << "Registration test passed\n";
    }

    {
        std::cout << "Priority test\n";

        Router r;

        r.get("/users/:id", [](Context&) {});
        r.get("/users/cool_route", [](Context&) {});
        r.get("/users/very_specific_route", [](Context&) {});
        r.get("/users", [](Context&) {});

        Route* route;

        route = r.find(HttpMethod::Get, "/users");
        assert(route != nullptr);
        assert(route->pattern() == "/users");

        route = r.find(HttpMethod::Get, "/users/cool_route");
        assert(route != nullptr);
        assert(route->pattern() == "/users/cool_route");

        route = r.find(HttpMethod::Get, "/users/very_specific_route");
        assert(route != nullptr);
        assert(route->pattern() == "/users/very_specific_route");

        route = r.find(HttpMethod::Get, "/users/12345");
        assert(route != nullptr);
        assert(route->pattern() == "/users/:id");

        route = r.find(HttpMethod::Get, "/users/john");
        assert(route != nullptr);
        assert(route->pattern() == "/users/:id");

        std::cout << "Priority test passed\n";
    }

    std::cout << "Router test success\n";

    return 0;
}