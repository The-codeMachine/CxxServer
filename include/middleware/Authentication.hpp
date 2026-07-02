#pragma once

#include <WebServer.hpp>

namespace Middlewares {

	/// <summary>
	/// 
	/// This is the authentication functions. It 
	/// authenticates a user based off its session 
	/// id. This should be placed above the 
	/// authorization middleware to ensure that
	/// the user has been authenticated first. 
	/// 
	/// </summary>
	/// <param name=""></param>
	/// <param name="next"></param>
	void authentication(Context& ctx, NextFunction next);

} // namespace Middlewares