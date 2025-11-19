#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "lex.h"
#include "syntax.h"
#include "file.h"
using namespace std;

#define PATH "main.in"
#define LL1 "ll1.txt"
vector<File*> programs;

Lex* lexer = new Lex;
Syntax* syntaxer = new Syntax;

int main(int argc, char* argv[]) {
	string path = (argc > 2 ? argv[2] : LL1);
	ifstream file(path);
	if (!file.is_open()) {
		cout << "[INTERNAL ERROR] Can't open file with LL(1) table";
		return 0;
	}
	syntaxer->loadTable(file);
	path = (argc > 1 ? argv[1] : PATH);
	try {
		File* f = new File(path, lexer, syntaxer);
	}
	catch(const exception& e) {
		return 1;
	}
	cout << "Program correct";
}