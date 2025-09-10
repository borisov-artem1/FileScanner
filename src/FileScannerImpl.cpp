#include "../include/FileScannerImpl.h"
#include <fstream>
#include <string>
#include <exception>
#include "../md5/md5.h"

std::optional<std::string> FileScannerImpl::compute_MD5(std::atomic<size_t>& unprocessed_files) {
	MD5 md5;
	std::vector<char> buffer(bufSize);

	std::ifstream filestream(file, std::ios::binary);

	if (!filestream.is_open()) {
		unprocessed_files++;
		return std::nullopt;
	}

	while (filestream.good()) {
		filestream.read(buffer.data(), bufSize);
		std::streamsize readSize = filestream.gcount();
		if (readSize > 0) {
			md5.update(buffer.data(), readSize);
		}
	}

	md5.finalize();
	filestream.close();
	return md5.hexdigest();
}

void FileScannerImpl::load_file(const std::string& path) {
	file = path;
}
