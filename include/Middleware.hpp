#pragma once

#include <functional>

class Context;

using NextFunction = std::function<void()>;

using Middleware = std::function<void(Context&, NextFunction)>;

namespace Auth {

    Middleware requireAuth();

    Middleware requireRole(const std::string& role);

}