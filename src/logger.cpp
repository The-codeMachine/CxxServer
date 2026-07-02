#include <Logger.hpp>

#define FMT_UNICODE 0
#include <spdlog/sinks/daily_file_sink.h>

#include <iostream>
#include <vector>

namespace LogManager {

	inline constexpr size_t LOGGERS_SIZE = 5;

	enum class LoggerType : uint16_t {
		ACCESS,
		AUDIT,
		DATABASE,
		REQUEST,
		SECURITY
	};

	/// <summary>
	/// 
	/// Converts a LoggerType into a uint16_t
	/// 
	/// </summary>
	/// <param name="lt"></param>
	/// <returns>Uint16_t represent lt</returns>
	inline uint16_t _convert_logger_type(LoggerType lt) {
		return static_cast<uint16_t>(lt);
	}

	/// <summary>
	/// 
	/// Creates a daily logger with the following rules:
	///  - Max of 30 files per day
	///  - Rotates daily at midnight local time
	///  - Format: [log level] [YYYY-MM-DD HH:MM::SS] message
	/// 
	/// </summary>
	/// <param name="name"></param>
	/// <param name="file"></param>
	/// <returns>The constructed logger</returns>
	inline std::shared_ptr<spdlog::logger> _create_daily_logger(const std::string& name, const std::string& file) {
		auto sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(file, 0, 0, false, 30);
		
		auto logger = std::make_shared<spdlog::logger>(name, sink);
		logger->set_pattern("[%L] [%Y-%m-%d %H:%M:%S] %v");
		logger->flush_on(spdlog::level::warn);

		return logger;
	}

	std::vector<std::shared_ptr<spdlog::logger>> _loggers;

	void initialize(const std::filesystem::path& logDirectory) {
		_loggers.reserve(LOGGERS_SIZE);

		_loggers.push_back(_create_daily_logger("access", logDirectory.string() + "access.log"));
		_loggers.push_back(_create_daily_logger("audit", logDirectory.string() + "audit.log"));
		_loggers.push_back(_create_daily_logger("database", logDirectory.string() + "database.log"));
		_loggers.push_back(_create_daily_logger("request", logDirectory.string() + "request.log"));
		_loggers.push_back(_create_daily_logger("security", logDirectory.string() + "security.log"));
	}

	std::shared_ptr<spdlog::logger> access() {
		return _loggers[_convert_logger_type(LoggerType::ACCESS)];
	}

	std::shared_ptr<spdlog::logger> audit() {
		return _loggers[_convert_logger_type(LoggerType::AUDIT)];
	}

	std::shared_ptr<spdlog::logger> database() {
		return _loggers[_convert_logger_type(LoggerType::DATABASE)];
	}

	std::shared_ptr<spdlog::logger> request() {
		return _loggers[_convert_logger_type(LoggerType::REQUEST)];
	}

	std::shared_ptr<spdlog::logger> security() {
		return _loggers[_convert_logger_type(LoggerType::SECURITY)];
	}

	void testLogger() {
		std::cout << "Logger test\n";

		initialize("logs/");

		auto logger = audit();
		logger->info("This is a test log");
		logger->info("This is some test arguments: {}, {}, {}, {}", 55, 1404, 
			"there is this really hot, and beautiful, and pretty, and amazing girl IK", 'a');

		std::cout << "Logger test success\n";
	}

} // namespace LogManager