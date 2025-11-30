#include "LexicalAnalysis.h"
#include "SyntaxAnalysis.h"
#include "SemanticAnalysis.h"
#include "fileHelper.h"

#include <fstream>

int main() {
	LexicalAnalysis lexer;
	SyntaxAnalysis  syntax;
	
	
	
	int lexicalErrorCount = 0;
	int syntaxErrorCount  = 0;
	int semanticErrorCount = 0;
	
	LinesOfCode programLines = readCodeFromFile("program.txt");
	
	lexicalErrorCount = lexer.checkLexical(programLines);

	std::cout << "Lexical Error Count: " << lexicalErrorCount << '\n';
	
	// If no lexical errors, continue to syntax analysis
	if (lexicalErrorCount > 0) {
		return 0; // stop here
	}

	syntaxErrorCount = syntax.checkSyntax(programLines);
	std::cout << "Syntax Error Count: " << syntaxErrorCount << '\n';

	if (syntaxErrorCount > 0) {
		return 0; // stop here
	}

	const auto& declaredVars = syntax.getDeclaredVariables();

	SemanticAnalysis semantic(declaredVars);
	semanticErrorCount = semantic.checkSemantics(programLines, declaredVars);

	if (lexicalErrorCount == 0 && syntaxErrorCount == 0 && semanticErrorCount == 0) {
		std::cout << "YOUR CODE IS LEXICALLY, SYNTACTICALLY, SEMANTICALLY CORRECT.\n";
	}
	
	return 0;
}