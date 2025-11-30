#include <string>
#include <vector>
#include <cctype>
#include "LexicalAnalysis.h"

using std::string;

class SyntaxAnalysis : public LexicalAnalysis{
public:
	
	bool isValidStatement(const Tokens& tokens) {
		if (tokens.empty()) {
			return true;
		}

		// If any token is classified as invalid, whole line is invalid.
		for (const Token& token : tokens) {
			if (token.type == TokenType::Invalid) {
				return false;
			}
		}

		// Variable Declaration | var IDENTIFIER
		if (tokens[0].type == TokenType::var) {
			string identifier = tokens[1].lexeme;

			// Add variable to declared variable set
			declaredVariables.insert(identifier);

			return tokens.size() == 2 &&
				tokens[1].type == TokenType::Identifier;
		}

		// Assignment | assign IDENTIFER NUMBER
		if (tokens[0].type == TokenType::assign) {
			return tokens.size() == 3 &&
				tokens[1].type == TokenType::Identifier;
			tokens[2].type == TokenType::Number;
		}

		// Increment | inc IDENTIFIER
		if (tokens[0].type == TokenType::inc) {
			return tokens.size() == 2 &&
				tokens[1].type == TokenType::Identifier;
		}

		// Output | show IDENTIFER
		if (tokens[0].type == TokenType::show) {
			return tokens.size() == 2 &&
				tokens[1].type == TokenType::Identifier;
		}

		// All remaining are not valid tokens
		return false;
	}

	int checkSyntax(const LinesOfCode& program) {
		int syntaxErrorCount = 0;
		for (const string& line : program) {
			syntaxErrors.clear();
			Tokens lineTokens = LexicalAnalysis::tokenizeLine(line);
			
			bool validStatement = isValidStatement(lineTokens);
			if (validStatement) {
				continue;
			}
			else {
				for (const Token& token : lineTokens) {
					syntaxErrors.push_back(token);
				}
			}

			if (!syntaxErrors.empty()) {
				std::cout << "Invalid Statement: ";
				for (const Token& error : syntaxErrors) {
					std::cout << error.lexeme << " ";
				}
				std::cout << '\n';
				syntaxErrorCount++;
			}
		}
		return syntaxErrorCount;
	}

	const std::unordered_set<string>& getDeclaredVariables() const {
		return declaredVariables;
	}

protected:
	Tokens syntaxErrors;
	std::unordered_set<string> declaredVariables;
};