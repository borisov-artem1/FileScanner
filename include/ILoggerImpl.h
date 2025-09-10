#pragma once
#include "ILogger.h"
#include <fstream>
#include <mutex>

class SCANNER_CORE_API ILoggerImpl : public ILogger {

public:
	explicit ILoggerImpl(const std::filesystem::path& path);

	~ILoggerImpl() override { if (file.is_open()) file.close(); }

	void logFile(const std::filesystem::path& path
		, const std::string& hash
		, const std::string& verdict) override;

	void logError(const std::filesystem::path& path, const std::string& error_message) override;


private:
	std::string getCurrentTime() const;

	std::filesystem::path loggerFilePath;
	std::ofstream file;
	mutable std::mutex mtx;

};

class LoggerFactory {
public:
	static std::unique_ptr<ILogger> createLogger(const std::filesystem::path& path) {
		return std::make_unique<ILoggerImpl>(path);
	}
};