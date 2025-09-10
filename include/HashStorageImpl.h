#pragma once
#include "HashStorage.h"
#include <string>

class SCANNER_CORE_API HashStorageImpl : public HashStorage {
public:
	HashStorageImpl(std::string_view path);
	std::string verdict(const std::string& hash) override;
	bool contains(const std::string& hash) override;

private:
	std::ifstream file;
	std::unordered_map<std::string, std::string> hashes;
};