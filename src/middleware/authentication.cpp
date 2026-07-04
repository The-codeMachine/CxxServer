#include <middleware/Authentication.hpp>

namespace Middlewares {

	void authentication(Context& ctx, NextFunction next) {
		if (auto sessionId = ctx.cookie(SESSION_COOKIE_NAME)) {
			if (auto session = ctx.mng().authenticate(*sessionId)) {
				ctx.setSession(session);
			}
		}

		next();
	}

} // namespace Middlewares