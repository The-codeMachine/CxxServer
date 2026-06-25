#pragma once

#include <Context.hpp>

#include <functional>
#include <vector>

enum class HttpMethod {
    Get,
    Post,
    Put, 
    Patch,
    Delete,
    Head,
    Options
};

using RouteHandler = std::function<void(Context&)>;

class Route {
public:
    Route(HttpMethod method, const std::string& pattern, RouteHandler handler);

    [[nodiscard]] HttpMethod method() const noexcept;
    [[nodiscard]] const std::string& pattern() const noexcept;

    [[nodiscard]] bool matches(const std::string& requestPath, 
        std::unordered_map<std::string, std::string>& parameters) const;

    void execute(Context& context) const;

private:
    HttpMethod _method;
    std::string _pattern;
    RouteHandler _handler;

    std::vector<std::string> _segments;
};