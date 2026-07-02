#include <middleware/RequestLogging.hpp>

#include <Logger.hpp>

#include <chrono>
#include <iostream>

namespace Middlewares {

	void RequestLogger(Context& ctx, NextFunction next) {
		auto start = std::chrono::steady_clock::now();

		next();

		auto end = std::chrono::steady_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

		LogManager::request().info("[Request Id {}] {} {} IP: {} Status: {} Time: {} ms",
			ctx.requestId(), ctx.method(), ctx.path(), ctx.ipAddress(), ctx.status(), 
			elapsed.count());
	}

} // namespace Middlewares