#include <middleware/Authentication.hpp>

namespace Middlewares {

	void authentication(Context& ctx, NextFunction next) {
		if (auto sessionId = ctx.cookie("session_id")) {
			if (auto session = ctx.mng().authenticate(*sessionId)) {
				ctx.setSession(session);
				next();
			}
		}

		next();
	}

} // namespace Middlewares