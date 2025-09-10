#pragma once
#include <functional>
#include <filesystem>
#include "export.h"

class SCANNER_CORE_API DirectoryScanner {
public:
	using ScanCallback = std::function<void(const std::filesystem::path&)>;
	using ErrorCallback = std::function<void(const std::filesystem::path&, const std::error_code&)>;
	//virtual bool scan(bool recursive = true) = 0;
	virtual void scan(ScanCallback scanCb, ErrorCallback errorCb = nullptr) = 0;
	virtual std::vector<std::filesystem::path> getFiles() = 0;
	virtual std::vector<std::filesystem::path> getDirectories() = 0;
private:
	virtual void recursive_scan(const std::filesystem::path& dir) = 0;

};