#include "../include/HashStorageImpl.h"

HashStorageImpl::HashStorageImpl(std::string_view path) {
	std::string pathToFile(path);
	file.open(pathToFile);

	if (!file.is_open()) {
		throw std::runtime_error("Error while opening file, name: " + pathToFile);
	}

	std::string line;
	while (std::getline(file, line)) {
		auto position = line.find(";");

		if (position != std::string::npos) {
			std::string hash = line.substr(0, position);
			std::string verdict = line.substr(position + 1);

			hashes[hash] = verdict;
		}
		else {
			std::cerr << "Failed to parse csv";
		}
	}
};


std::string HashStorageImpl::verdict(const std::string& hash) {
	if (hashes.contains(hash)) {
		return hashes[hash] + " -- INFECTED!!!";
	} else {
		return "Ok!!!";
	}
}

bool HashStorageImpl::contains(const std::string& hash) {
	return hashes.contains(hash);
}