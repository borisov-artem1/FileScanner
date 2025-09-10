#pragma once
#include <iostream>
#include <unordered_map>
#include "FileScanner.h"
#include <fstream>

class SCANNER_CORE_API FileScannerImpl : public FileScanner {
public:
	FileScannerImpl() = default;
	FileScannerImpl(const FileScannerImpl& other) = delete;
	FileScannerImpl& operator=(const FileScannerImpl& other) = delete;

	FileScannerImpl(FileScannerImpl&& other) = default;
	FileScannerImpl& operator=(FileScannerImpl&& other) = default;

	std::optional<std::string> compute_MD5(std::atomic<size_t>& unprocessed_files) override;

private:
	void load_file(const std::string& path) override;

	static constexpr std::size_t bufSize = 8192;
	std::string file;
};
