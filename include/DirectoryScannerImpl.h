#pragma once
#include "DirectoryScanner.h"

class SCANNER_CORE_API DirectoryScannerImpl : public DirectoryScanner {
public:
	DirectoryScannerImpl() : path(std::filesystem::current_path()) {}
	explicit DirectoryScannerImpl(std::string_view path) : path(path) {}
	explicit DirectoryScannerImpl(std::filesystem::path& path) : path(path) {}

	void scan(ScanCallback scanCb, ErrorCallback errorCb = nullptr) override;
	std::vector<std::filesystem::path> getFiles() override;
	std::vector<std::filesystem::path> getDirectories() override;
	
private:
	void recursive_scan(const std::filesystem::path& dir) override;
	void entry_processing(const std::filesystem::directory_entry&);

	std::filesystem::path path;
	ScanCallback scanner = nullptr;
	ErrorCallback err = nullptr;
	std::error_code ec;
};
