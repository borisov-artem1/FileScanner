#include "../include/ILoggerImpl.h"

ILoggerImpl::ILoggerImpl(const std::filesystem::path& path) : loggerFilePath(path) {

	file.open(loggerFilePath, std::ios::out | std::ios::trunc);

	if (!file.is_open()) {
		throw std::runtime_error("Log file unavailable");
	}

	file << "====== File logger ======" << std::endl;
	file << "Created in: " << getCurrentTime() << std::endl;
	file << "=========================" << std::endl;
}

void ILoggerImpl::logFile(const std::filesystem::path& path
	, const std::string& hash
	, const std::string& verdict)
{
	std::lock_guard lock(mtx);
	file << "Time: " << getCurrentTime() << std::endl;
	file << "File: " << path << std::endl;
	file << "Hash: " << hash << std::endl;
	file << "Verdict: " << verdict << std::endl;
}

void ILoggerImpl::logError(const std::filesystem::path& path, const std::string& error_message)
{
	std::lock_guard lock(mtx);

	file << "Time: " << getCurrentTime() << std::endl;
	file << "File: " << path << std::endl;
	file << "Error: " << error_message << std::endl;
}

std::string ILoggerImpl::getCurrentTime() const
{
	std::stringstream sstream;
	auto now = std::chrono::system_clock::now();
	std::time_t t = std::chrono::system_clock::to_time_t(now);
	sstream << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S");
	return sstream.str();
}
