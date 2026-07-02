#include <Logger.hpp>

#define FMT_UNICODE 0
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/spdlog.h>

#include <iostream>
#include <vector>
#include <filesystem>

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
	inline uint16_t _to_index(LoggerType type) {
		return static_cast<uint16_t>(type);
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
	inline std::shared_ptr<spdlog::logger> _create_daily_logger(const std::string& name, const std::filesystem::path& file) {
		// daily_file_sink_mt constructor expects a filename (string) and does not
		// accept a max-files parameter. Convert path to string and remove the
		// unsupported last argument.
		auto sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(file.string(), 0, 0, false);

		auto logger = std::make_shared<spdlog::logger>(name, sink);
		logger->set_pattern("[%L] [%Y-%m-%d %H:%M:%S] %v");
		logger->set_level(spdlog::level::info);
		logger->flush_on(spdlog::level::warn);

		spdlog::register_logger(logger);

		return logger;
	}

	static std::vector<std::shared_ptr<spdlog::logger>> _loggers;

	void initialize(const std::filesystem::path& logDirectory) {
		std::filesystem::create_directories(logDirectory);

		_loggers.resize(LOGGERS_SIZE);

		_loggers[_to_index(LoggerType::ACCESS)]		= _create_daily_logger("access", logDirectory.string() + "access.log");
		_loggers[_to_index(LoggerType::AUDIT)]		= _create_daily_logger("audit", logDirectory.string() + "audit.log");
		_loggers[_to_index(LoggerType::DATABASE)]	= _create_daily_logger("database", logDirectory.string() + "database.log");
		_loggers[_to_index(LoggerType::REQUEST)]	= _create_daily_logger("request", logDirectory.string() + "request.log");
		_loggers[_to_index(LoggerType::ACCESS)]		= _create_daily_logger("security", logDirectory.string() + "security.log");

		spdlog::flush_every(std::chrono::seconds(5));
	}

	spdlog::logger& access() {
		return *_loggers[_to_index(LoggerType::ACCESS)];
	}

	spdlog::logger& audit() {
		return *_loggers[_to_index(LoggerType::AUDIT)];
	}

	spdlog::logger& database() {
		return *_loggers[_to_index(LoggerType::DATABASE)];
	}

	spdlog::logger& request() {
		return *_loggers[_to_index(LoggerType::REQUEST)];
	}

	spdlog::logger& security() {
		return *_loggers[_to_index(LoggerType::SECURITY)];
	}

	void testLogger() {
		std::cout << "Logger test\n";

		initialize("logs/");

		auto logger = audit();
		logger.info("This is a test log");
		logger.info("This is some test arguments: {}, {}, {}, {}", 55, 1404, 
			"there is this really hot, and beautiful, and pretty, and amazing girl IK", 'a');

		std::cout << "Logger test success\n";
	}

} // namespace LogManager