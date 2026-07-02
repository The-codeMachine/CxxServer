#pragma once

#define FMT_UNICODE 0
#include <spdlog/logger.h>

#include <filesystem>

namespace LogManager {

	/// <summary>
	/// 
	/// Initializes all of the loggers for all subsystems, and
	/// systems. 
	/// 
	/// </summary>
	/// <param name="logDirectory"></param>
	void initialize(const std::filesystem::path& logDirectory);

	/// <summary>
	/// 
	/// Returns a logger for the access systems.
	/// 
	/// Logs to the specified log directory -> access.log. It uses
	/// the format: [log level] [YYYY-MM-DD HH:MM::SS] message. 
	/// Has a maximum of 30 files, and rotates daily at midnight 
	/// (localtime).
	/// 
	/// </summary>
	/// <returns>A logger for access systems</returns>
	std::shared_ptr<spdlog::logger> access();

	/// <summary>
	/// 
	/// Returns a logger for the audit systems. 
	/// 
	/// Logs to the specified log directory -> access.log. It uses
	/// the format: [log level] [YYYY-MM-DD HH:MM::SS] message. 
	/// Has a maximum of 30 files, and rotates daily at midnight 
	/// (localtime).
	/// 
	/// </summary>
	/// <returns>A logger for the audit systems</returns>
	std::shared_ptr<spdlog::logger> audit();

	/// <summary>
	/// 
	/// Returns a logger for the database systems.
	/// 
	/// Logs to the specified log directory -> access.log. It uses
	/// the format: [log level] [YYYY-MM-DD HH:MM::SS] message. 
	/// Has a maximum of 30 files, and rotates daily at midnight 
	/// (localtime).
	/// 
	/// </summary>
	/// <returns>A logger for database systems</returns>
	std::shared_ptr<spdlog::logger> database();

	/// <summary>
	/// 
	/// Returns a logger for the security systems.
	///  
	/// Logs to the specified log directory -> access.log. It uses
	/// the format: [log level] [YYYY-MM-DD HH:MM::SS] message. 
	/// Has a maximum of 30 files, and rotates daily at midnight 
	/// (localtime).
	/// 
	/// </summary>
	/// <returns>A logger for the security system</returns>
	std::shared_ptr<spdlog::logger> request();

	/// <summary>
	/// 
	/// Returns a logger for the security systems.
	///  
	/// Logs to the specified log directory -> access.log. It uses
	/// the format: [log level] [YYYY-MM-DD HH:MM::SS] message. 
	/// Has a maximum of 30 files, and rotates daily at midnight 
	/// (localtime).
	/// 
	/// </summary>
	/// <returns>A logger for the security system</returns>
	std::shared_ptr<spdlog::logger> security();

	/// <summary>
	/// 
	/// A basic test of the logger. 
	/// 
	/// </summary>
	void testLogger();

} // namespace LogManager