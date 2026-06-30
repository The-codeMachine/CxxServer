#pragma once

#include <spdlog/logger.h>

class Logger {
public:
	explicit Logger(std::shared_ptr<spdlog::logger> logger);

	template<typename... Args>
	void info(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->info(fmt, args);
	}

	template<typename... Args>
	void warn(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->warn(fmt, args);
	}

	template<typename... Args>
	void error(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->error(fmt, args);
	}

	template<typename... Args>
	void debug(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->debug(fmt, args);
	}

private:
	std::shared_ptr<spdlog::logger> _logger;

};

namespace LoggerFactory {

	/// <summary>
	/// 
	/// Creates and returns a logger instance which
	/// rotates a file daily at the specified hour
	/// and minute. Default is at midnight (00:00).
	/// 
	/// An example message:
	/// [info] 04/14/26 14:43:16 User id: 4756 attempted to gain access to a place he does not have permission over
	/// 
	/// </summary>
	/// <param name="filename"></param>
	/// <param name="hour"></param>
	/// <param name="minute"></param>
	/// <param name="name"></param>
	/// <returns>The daily rotating file constructed</returns>
	Logger dailyFile(const std::string& filename, int hour = 0, int minute = 0, const std::string& name);

	/// <summary>
	/// 
	/// Creates and returns a logger instance which
	/// rotates a file based off its size. The size
	/// given is provided in bytes. Default is 10 MB. 
	/// 
	/// An example message:
	/// [info] 04/14/26 14:43:16 User id: 4756 attempted to gain access to a place he does not have permission over
	/// 
	/// </summary>
	/// <param name="filename"></param>
	/// <param name="size"></param>
	/// <param name="name"></param>
	/// <returns>The rotating file constructed</returns>
	Logger rotating(const std::string& filename, int size = 10 * 1024 * 1024, const std::string& name);

	/// <summary>
	/// 
	/// Makes a logger based off a custom sink. 
	/// 
	/// </summary>
	/// <param name="sink"></param>
	/// <returns>A logger constructed from a base sink</returns>
	Logger custom(std::shared_ptr<spdlog::sinks::sink> sink, const std::string& name);

} // namespace LoggerFactory