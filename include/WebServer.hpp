#pragma once

#include "Middleware.hpp"
#include "Route.hpp"

#include <functional>
#include <memory>
#include <string>

class Database;
class RouteGroup;
class SessionManager;
class TemplateEngine;

class WebServer {
public:
    explicit WebServer(Database& database);

    ~WebServer();

    // Routes

    WebServer& get(const std::string& path, RouteHandler handler);
    WebServer& post(const std::string& path, RouteHandler handler);
    WebServer& put(const std::string& path, RouteHandler handler);
    WebServer& patch(const std::string& path, RouteHandler handler);
    WebServer& del(const std::string& path, RouteHandler handler);

    // Groups

    RouteGroup group(const std::string& prefix);

    // Middleware

    WebServer& use(Middleware middleware);
    WebServer& use(const std::string& path, Middleware middleware);

    // Static Files

    void staticFiles(const std::string& route, const std::string& directory);

    // Errors

    void error(int statusCode, RouteHandler handler);

    // Authentication

    void requireAuth(const std::string& path);
    void requireRole(const std::string& path, const std::string& role);

    // Logging

    void enableLogging();

    // Templates

    TemplateEngine& templates();

    // Server Lifecycle

    bool start(const std::string& host, uint16_t port);

    void stop();

private:
    class Impl;

    std::unique_ptr<Impl> _impl;
};