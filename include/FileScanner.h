#pragma once
#include <iostream>
#include <filesystem>
#include <optional>
#include "export.h"


class SCANNER_CORE_API FileScanner {
public:
	virtual std::optional<std::string> compute_MD5(std::atomic<size_t>& unprocessed_files) = 0;

	template <class PathType>
	requires std::convertible_to<PathType, std::string_view> ||
			 std::convertible_to<std::decay_t<PathType>, std::filesystem::path>
	void load(PathType&& path) {
		std::string path_str = convert_type(std::forward<PathType>(path));
		load_file(path_str);
	}

private:
	virtual void load_file(const std::string& path) = 0;

	template <class Path>
	static std::string convert_type(Path&& path) {
		if constexpr (std::convertible_to<Path, std::string_view>) {
			return std::string(std::forward<Path>(path));
		} else if constexpr (std::convertible_to<std::decay_t<Path>, std::filesystem::path>) {
			return std::filesystem::path(std::forward<Path>(path)).string();
		}
	}

};
