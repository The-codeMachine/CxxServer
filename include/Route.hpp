#pragma once

#include <functional>
#include <string>
#include <vector>

class Context;

enum class HttpMethod {
    GET,
    POST,
    PUT,
    PATCH,
    DELETE_,
    OPTIONS,
    HEAD
};

using RouteHandler = std::function<void(Context&)>;

struct Route {
    HttpMethod method;

    std::string path;

    RouteHandler handler;
};

#include <Middleware.hpp>

class WebServer;

class RouteGroup {
public:
    RouteGroup(WebServer& server, std::string prefix);

    RouteGroup& use(Middleware middleware);

    RouteGroup& get(const std::string& path, RouteHandler handler);

    RouteGroup& post(const std::string& path, RouteHandler handler);

    RouteGroup& put(const std::string& path, RouteHandler handler);

    RouteGroup& patch(const std::string& path, RouteHandler handler);

    RouteGroup& del(const std::string& path, RouteHandler handler);

private:
    WebServer* _server;

    std::string _prefix;
};