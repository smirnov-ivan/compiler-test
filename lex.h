#pragma once
#include <vector>
#include "static.h"
#include "token.h"
using namespace std;

class Lex {
	private:
		static bool isNothing(char c);
		static bool isLetter(char c);
		static bool isDigit(char c);
		static int getIdentifierEnd(const string& s, int i);
		static int getIntegerEnd(const string& s, int i);
		static int getRealEnd(const string& s, int i);
		static int getKeywordEnd(const string& s, int i, int& res);
		static int getDelimiterEnd(const string& s, int i, int& res);
	public:
		pair<int, int> getToken(const string& tok);
		static int analyze(string& input, vector<string>& identifiers, vector<pair<int, string>>& constants, vector<token>& tokens, vector<int>& lexPositions, vector<int>& lexLines);
};
