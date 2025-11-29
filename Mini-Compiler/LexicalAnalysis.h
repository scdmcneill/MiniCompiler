#pragma once
#include <vector>
#include <string>
#include <unordered_set>
#include <iostream>

namespace lexicalAnalysis {
	using std::string;
	using std::vector;
	using words = vector<string>;
	
	const std::unordered_set<string> RESERVED_WORDS{
		"var",
		"assign",
		"inc",
		"show"
	};
}

using namespace lexicalAnalysis;

class LexicalAnalysis {
public:
	
	bool isValidToken(const string& token) {
		bool beginsLowerCase;
		bool containsNoSpecialChars;
		bool validToken;

		char beginningChar = token.at(0);

		if (!std::islower(beginningChar))
			beginsLowerCase = false;
		else
			beginsLowerCase = true;

		// Ensure Identifier does not contain special characters
		for (char c : token) {
			if (!std::isalnum(c)) {
				containsNoSpecialChars = false;
				break;
			}
			else
				containsNoSpecialChars = true;
		}

		if (beginsLowerCase == false || containsNoSpecialChars == false)
			validToken = false;
		else
			validToken = true;

		return validToken;
	}

	bool isValidNumber(const string& number) {
		bool isPositiveNumber;
		bool isFloatingPoint;
		bool validNumber;

		int num = std::stoi(number);
		if (num < 0)
			isPositiveNumber = false;
		else
			isPositiveNumber = true;

		for (char c : number) {
			if (c == '.') {
				isFloatingPoint = true;
				break;
			}
			else
				isFloatingPoint = false;
		}

		if (!isPositiveNumber || isFloatingPoint) {
			validNumber = false;
		}
		else
			validNumber = true;
	}

	bool isReservedWord(const string& token) {
		return RESERVED_WORDS.count(token) > 0;
	}

	void lexicalAnalysis(const words& tokens) {
		for (const string& token : tokens) {
			bool validToken = isValidToken(token);
			bool validNumber = isValidNumber(token);
			
			if (!validToken || !validNumber) {
				lexicalErrors.push_back(token);
			}
		}

		if (!lexicalErrors.empty()) {
			for (string error : lexicalErrors) {
				std::cout << "Invalid Token: " << error << '\n';
			}
		}
	}

private:
	words lexicalErrors;
};