#pragma once
#include <vector>
#include "token.h"
#include "lex.h"
#include "syntax.h"
#include <iostream>
#include <fstream>
using namespace std;

#define ERROR_PREVIEW 10

class File
{
	private:
		Lex* lexer = nullptr;
		Syntax* syntaxer = nullptr;

		string program;
		vector<token> tokens;
		vector<string> identifiers;
		vector<pair<int, string>> constants;
		vector<int> lexPositions;
		vector<int> lexLines;
		queue<pair<int, int>> rpn;

	public:
		File(const string& path, Lex* lexer, Syntax* syntaxer);
		void printError(int position, int line);
};

