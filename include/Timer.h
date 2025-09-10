#pragma once
#include <chrono>
#include <iostream>
#include "export.h"

class SCANNER_CORE_API Timer {
public:
	Timer(size_t& total_files, std::atomic<size_t>& infected_files, std::atomic<size_t>& unprocessed_files, const std::string& name = "")
		: name(name)
		, start(std::chrono::high_resolution_clock::now())
		, total_files(total_files)
		, infected_files(infected_files)
		, unprocessed_files(unprocessed_files) {
		std::cout << "Starting scanning..." << std::endl;
	}

	~Timer() {
		auto end = std::chrono::high_resolution_clock::now();

		auto duration = end - start;
		auto total_time = std::chrono::duration_cast<std::chrono::milliseconds>(duration);

		auto hours = total_time.count() / 3600000;
		auto minutes = (total_time.count() % 3600000) / 60000;
		auto seconds = (total_time.count() % 60000) / 1000;
		auto milliseconds = total_time.count() % 1000;


		std::cout << name << " took: " << std::fixed << std::setprecision(3);
		if (hours > 0) std::cout << hours << " h : ";
		if (minutes > 0) std::cout << minutes << " min : ";
		if (seconds > 0) std::cout << seconds << " sec : ";
		std::cout << milliseconds << " ms" << std::endl;

		std::cout << "Total files scanning: " << total_files << std::endl;
		std::cout << "Infected files: " << infected_files << std::endl;
		std::cout << "Unprocessed files: " << unprocessed_files << std::endl;

	}

	
private:
	size_t& total_files;
	std::atomic<size_t>& infected_files;
	std::atomic<size_t>& unprocessed_files;
	std::string name;
	std::chrono::time_point <std::chrono::high_resolution_clock> start;
};