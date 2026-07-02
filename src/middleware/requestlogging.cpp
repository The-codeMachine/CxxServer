#include <middleware/RequestLogging.hpp>

#include <Logger.hpp>

#include <chrono>

namespace Middleware {

	void RequestLogger(Context& ctx, NextFunction next) {
		auto start = std::chrono::steady_clock::now();

		next();

		auto end = std::chrono::steady_clock::now();
		auto elapsed = end - start;

		LogManager::request()->info("[Request Id {}], {} {} IP: {} Status: {} Time: {} ms",
			ctx.requestId(), ctx.method(), ctx.path(), ctx.ipAddress(), ctx.status(), elapsed);
	}

} // namespace Middleware