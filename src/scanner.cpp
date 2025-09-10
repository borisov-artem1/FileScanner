#include "../include/scanner.h"
#include "../include/HashStorageImpl.h"
#include "../include/FileScannerImpl.h"
#include "../include/DirectoryScannerImpl.h"
#include "../include/Timer.h"
#include <filesystem>
#include "../include/ILoggerImpl.h"
#include "../include/ThreadPool.h"

void start(std::filesystem::path& path, std::filesystem::path& logFile, std::filesystem::path& baseFile) {

	std::filesystem::path currentDir = std::filesystem::current_path().parent_path().parent_path().parent_path();

	size_t thread_count = std::thread::hardware_concurrency();
	ThreadPool pool(thread_count);

	HashStorageImpl hs(baseFile.string());
	auto logger = LoggerFactory::createLogger(logFile);

	size_t total_files = 0;
	std::atomic<size_t> infected_files = 0;
	std::atomic<size_t> unprocessed_files = 0;
	size_t batch_size = 1000;

	DirectoryScannerImpl scanner(path);
	Timer timer(total_files, infected_files, unprocessed_files, "Scanning directory");
	std::vector<std::filesystem::path> files;

	scanner.scan([&files, &logger](const std::filesystem::path& path) {
		if (std::filesystem::is_regular_file(path)) {
			files.push_back(path);
		}
	}, [&logger](const std::filesystem::path& path, const std::error_code& ec) {
			logger->logError(path, ec.message());
	});

	total_files = files.size();

	for (size_t i = 0; i < total_files; i += batch_size) {

		std::vector<std::future<void>> futures;
		auto batch_end = std::min(i + batch_size, total_files);

		for (size_t j = i; j < batch_end; j++) {
			futures.push_back(pool.enqueue([&, path = files[j]] {
				FileScannerImpl fs;
				fs.load(path);
				auto maybe_hash = fs.compute_MD5(unprocessed_files);
				if (maybe_hash.has_value()) {
					std::string hash = maybe_hash.value();
					if (hs.contains(hash)) {
						infected_files++;
					}
					logger->logFile(path, hash, hs.verdict(hash));
				}
				else {
					logger->logError(path, "Not enough rights");
				}
			}));
		}

		for (auto& future : futures) {
			future.get();
		}
	}

}


int main(int argc, char* argv[])
{
	if (argc < 7) {
		std::cerr << "Usage: " << argv[0] << "scanner.exe --base <file.csv> --log <file.log> --path <path>" << std::endl;
		return 1;
	}
	
	/*std::filesystem::path baseFile = std::filesystem::current_path().parent_path().parent_path().parent_path() / "src" / "test.csv";
	std::filesystem::path logFile = std::filesystem::current_path().parent_path().parent_path().parent_path() / "log" / "config.log";
	std::filesystem::path scanningDir = std::filesystem::current_path().parent_path().parent_path().parent_path();*/

	std::filesystem::path baseFile;
	std::filesystem::path logFile;
	std::filesystem::path scanningDir;

	for (int i = 1; i < argc; i++) {
		std::string arg = argv[i];
		if (arg == "--base" && i + 1 < argc) {
			baseFile = argv[++i];
		}
		else if (arg == "--log" && i + 1 < argc) {
			logFile = argv[++i];
		}
		else if (arg == "--path" && i + 1 < argc) {
			scanningDir = argv[++i];
		}
		else {
			std::cerr << "Unknown param: " << argv[i];
			return 1;
		}
	}

	try {
		start(scanningDir, logFile, baseFile);
	}
	catch (std::exception& ex) {
		std::cerr << "Error: " << ex.what() << std::endl;
	}

	return 0;

}




/*
* std::filesystem::path currentDir = std::filesystem::current_path().parent_path().parent_path().parent_path();
	std::string pathToFile = currentDir.string() + "\\src\\1.txt";

	HashStorageImpl hs(currentDir.string() + "\\src\\test.csv");
	FileScannerImpl fs;
	auto logger = LoggerFactory::createLogger(currentDir / "log" / "config.log");
* 
* 
* 
* 
* size_t total_files = 0;
		size_t infected_files = 0;
		size_t unprocessed_files = 0;
		Timer timer(total_files, infected_files, unprocessed_files, "Scanning directory");
		DirectoryScannerImpl scanner(currentDir);
		
		scanner.scan([&hs, &fs, &infected_files, &total_files, &unprocessed_files, &logger](const std::filesystem::path& path) {
			if (std::filesystem::is_regular_file(path)) {
				fs.load(path);
				auto maybe_hash = fs.compute_MD5(total_files, unprocessed_files);
				if (maybe_hash.has_value()) {
					std::string hash = maybe_hash.value();
					if (hs.contains(hash)) {
						infected_files++;
					}
					logger->logFile(path, hash, hs.verdict(hash));
				} else {
					logger->logError(path, "Not enough rights");
				}
			}
		}, [&logger](const std::filesystem::path& path, const std::error_code& ec) {
				logger->logError(path, ec.message());
		});
*/