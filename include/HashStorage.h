#pragma once

#include <iostream>
#include <unordered_map>
#include <fstream>
#include "export.h"

class SCANNER_CORE_API HashStorage {
public:
	virtual std::string verdict(const std::string&) = 0;
	virtual bool contains(const std::string&) = 0;
};