#pragma once

#include <fstream>
#include <string>
#include <vector>

// Reads lines from filePath. Each line of code from filePath is inserted into a vector<string>.
std::vector<std::string> readLinesFromFile(const std::string& filePath) {
	std::ifstream inputFile(filePath);
	std::vector<std::string> lines;
	std::string currentLine;

	if (!inputFile.is_open()) {
		throw std::runtime_error("Could not open file" + filePath);
	}

	while (std::getline(inputFile, currentLine)) {
		lines.push_back(currentLine);
	}

	return lines;
}