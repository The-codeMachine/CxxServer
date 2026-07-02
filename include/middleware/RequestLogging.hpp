#pragma once

#include <WebServer.hpp>

namespace Middlewares {

	/// <summary>
	/// 
	/// This is the request logger. It logs analytics, 
	/// thing such as IP address, request id, time,
	/// route, and status. We recommend this near the 
	/// top of the chain, likely first or second. 
	/// 
	/// Output would be like:
	/// [Request Id 242] GET /api/students IP: 192.168.1.15 Status: 200 Time: 14 ms
	/// 
	/// Logged inside logs/request.log
	/// 
	/// </summary>
	/// <param name="ctx"></param>
	/// <param name="next"></param>
	void RequestLogger(Context& ctx, NextFunction next);

} // namespace Middlewares