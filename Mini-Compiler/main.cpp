#include "LexicalAnalysis.h"
#include "fileHelper.h"

#include <fstream>

int main() {
	words programLines = readLinesFromFile("program.txt");

	for (string line : programLines) {
		std::cout << line << '\n';
	}



	return 0;
}