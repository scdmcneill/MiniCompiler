#include "LexicalAnalysis.h"
#include <unordered_set>

using lexical::LinesOfCode;
using lexical::Tokens;
using std::string;
using VarSet = std::unordered_set<std::string>;


class SemanticAnalysis : public LexicalAnalysis{
public:
	SemanticAnalysis(const std::unordered_set<string>& declaredVars)
		: declaredVariables(declaredVars) {
	}

	int checkSemantics(const LinesOfCode& program,
		const VarSet& declaredVars) {
		VarSet initializedVars;
		VarSet duplicateDeclares;
		int errorCount = 0;

		for (const string& line : program) {
			Tokens tokens = tokenizeLine(line);
			
			if (tokens.empty()) {
				continue;
			}

			// Skip lines with invalid tokens (syntax phase should have flagged them)
			bool hasInvalid = false;
			for (const Token& token : tokens) {
				if (token.type == TokenType::Invalid) {
					hasInvalid = true;
					break;
				}
			}
			if (hasInvalid) {
				continue;
			}

			// Check Duplicate Declaration
			TokenType token0 = tokens[0].type;

			if (token0 == TokenType::var && tokens.size() == 2) {
				const string& varX = tokens[1].lexeme;

				if (duplicateDeclares.count(varX)) {
					std::cout << "Duplicate declaration: var " << varX << '\n';
					errorCount++;
				}
				else {
					duplicateDeclares.insert(varX);
				}
			}

			// Assignment Before Declaration
			else if (token0 == TokenType::assign && tokens.size() == 3) {
				const string& varX = tokens[1].lexeme;

				if (!declaredVariables.count(varX)) {
					std::cout << "Undeclared variable: assign " << varX << ' '
						<< tokens[2].lexeme << '\n';
					errorCount++;
				}
				else {
					initializedVars.insert(varX);
				}
			}

			// Increment before initialization
			else if (token0 == TokenType::inc && tokens.size() == 2) {
				const string& varX = tokens[1].lexeme;

				if (!initializedVars.count(varX)) {
					std::cout << "Uninitialized variable: inc " << varX << '\n';
					errorCount++;
				}
			}

			// Show before initialization
			else if (token0 == TokenType::show && tokens.size() == 2) {
				const string& varX = tokens[1].lexeme;

				if (!initializedVars.count(varX)) {
					std::cout << "Uninitialized variable: show " << varX << '\n';
					errorCount++;
				}
			}
		}
		return errorCount;
	}

private:
	const std::unordered_set<string>& declaredVariables;
};