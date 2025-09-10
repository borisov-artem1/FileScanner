#include "../include/DirectoryScannerImpl.h"

void DirectoryScannerImpl::scan(ScanCallback scanCb, ErrorCallback errorCb)
{
	scanner = std::move(scanCb);
	err = std::move(errorCb);
	recursive_scan(path);
}

std::vector<std::filesystem::path> DirectoryScannerImpl::getFiles()
{
	std::vector<std::filesystem::path> files;
	scan([&files](const std::filesystem::path& path) {

		if (std::filesystem::is_regular_file(path)) {
			files.push_back(path);
		}
	}, nullptr);

	return files;
}

std::vector<std::filesystem::path> DirectoryScannerImpl::getDirectories()
{
	std::vector<std::filesystem::path> dirs;
	scan([&dirs](const std::filesystem::path& path) {
		if (std::filesystem::is_directory(path)) {
			dirs.push_back(path);
		}
	}, nullptr);

	return dirs;
}

void DirectoryScannerImpl::recursive_scan(const std::filesystem::path& dir) 
{
	for (const auto& entry : std::filesystem::recursive_directory_iterator(
		dir, 
		std::filesystem::directory_options::skip_permission_denied, 
		ec)) {
		entry_processing(entry);
	}
}

void DirectoryScannerImpl::entry_processing(const std::filesystem::directory_entry& entry)
{
	if (ec) {
		if (err) {
			err(entry.path(), ec);
		}
		ec.clear();
		return;
	}

	if (scanner) {
		scanner(entry.path());
	}
}
