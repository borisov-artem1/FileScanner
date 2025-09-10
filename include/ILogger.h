#pragma once
#include <filesystem>
#include <iostream>
#include "export.h"

class SCANNER_CORE_API ILogger {

public:
	virtual ~ILogger() = default;

	virtual void logFile(const std::filesystem::path& path
		, const std::string& hash
		, const std::string& verdict) = 0;

	virtual void logError(const std::filesystem::path& path, const std::string& error_message) = 0;

};