#include <Logger.hpp>

#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/logger.h>

Logger::Logger(std::shared_ptr<spdlog::logger> logger) : _logger(logger) {}

namespace LoggerFactory {

	Logger dailyFile(const std::string& filename, int hour, int minute, const std::string& name) {
		auto sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(filename, hour, minute, false, 30);

		return custom(sink, name);
	}

	Logger rotating(const std::string& filename, int size, const std::string& name) {
		auto sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(filename, size, 16, false);

		return custom(sink, name);
	}

	Logger custom(std::shared_ptr<spdlog::sinks::sink> sink, const std::string& name) {
		auto logger = std::make_shared<spdlog::logger>(name, sink);

		logger->set_pattern("[%l] %D %T [T%t] %v");

		Logger log(logger);
		return log;
	}

} // namespace LoggerFactory