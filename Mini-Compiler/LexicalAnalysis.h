#pragma once
#include <vector>
#include <string>
#include <unordered_set>
#include <iostream>
#include <sstream>

enum class TokenType {
	var,
	assign,
	inc,
	show,
	Identifier,
	Number,
	Invalid
};

struct Token {
	TokenType type;
	std::string lexeme;
};

namespace lexical {
	using std::string;
	using std::vector;
	using LinesOfCode = vector<string>;
	using Tokens = vector<Token>;
	
	const std::unordered_set<string> RESERVED_WORDS{
		"var",
		"assign",
		"inc",
		"show"
	};
}

using namespace lexical;

class LexicalAnalysis {
public:
	bool isValidIdentifier(const string& lexeme) {
		if (lexeme.empty())
			return false;
		
		unsigned char firstChar = static_cast<unsigned char>(lexeme[0]);

		if (!std::islower(firstChar)) {
			return false;
		}
			
		for (size_t index = 1; index < lexeme.size(); ++index) {
			unsigned char c = static_cast<unsigned char>(lexeme[index]);
			if (!std::isalnum(c)) {
				return false;
			}
		}

		if (isReservedWord(lexeme)) {
			return false;
		}
		
		return true;
	}

	bool isValidNumber(const string& lexeme) {
		if (lexeme.empty())
			return false;
	
		for (unsigned char c : lexeme) {
			if (!std::isdigit(c))
				return false;
		}
		return true;
	}

	bool isReservedWord(const string& token) {
		return RESERVED_WORDS.count(token) > 0;
	}
	
	Tokens tokenizeLine(const string& lineOfCode) {
		Tokens tokens;
		std::istringstream stream(lineOfCode);
		string lexeme;

		while (stream >> lexeme) {
			if (lexeme == "var") {
				tokens.push_back({ TokenType::var, lexeme });
			}
			else if (lexeme == "assign") {
				tokens.push_back({ TokenType::assign, lexeme });
			}
			else if (lexeme == "inc") {
				tokens.push_back({ TokenType::inc, lexeme });
			}
			else if (lexeme == "show") {
				tokens.push_back({ TokenType::show, lexeme });
			}
			else if (isValidNumber(lexeme)) {
				tokens.push_back({ TokenType::Number, lexeme });
			}
			else if (isValidIdentifier(lexeme)) {
				tokens.push_back({ TokenType::Identifier, lexeme });
			}
			else {
				tokens.push_back({ TokenType::Invalid, lexeme });
			}
		}
		return tokens;
	}

	int checkLexical(const LinesOfCode& program) {
		int lexicalErrorCount = 0;
		for (const string& line : program) {
			lexicalErrors.clear();
			Tokens lineTokens = tokenizeLine(line);
			
			for (const Token& token : lineTokens) {
				if (token.type == TokenType::Invalid) {
					lexicalErrors.push_back(token);
				}
			}

			if (!lexicalErrors.empty()) {
				for (const Token& error : lexicalErrors) {
					std::cout << "Invalid Token: " << error.lexeme << '\n';
					lexicalErrorCount++;
				}
			}
		}
		return lexicalErrorCount;
	}

private:
	Tokens lexicalErrors;
};