#pragma once
#include <stack>
#include <vector>
#include <string>
#include <fstream>
#include <queue>
#include <unordered_map>
#include "token.h"
#include "static.h"
#include "lex.h"
using namespace std;

class Syntax {
	private:
		Lex lexer;
		/*
		First - lexem id, second - non - terminal id
		-1 at first position in value means that it's non-terminal,
		-2 means epsilon transition
		*/
		unordered_map<int, unordered_map<int, vector<pair<int, int>>>> table;
		stack<pair<int, int>> st;
		queue<pair<int, int>> rpn;
		int tokenToId(token t);
		bool areTokensEqual(const pair<int, int>& a, const pair<int, int>& b);
		
	public:
		int loadTable(ifstream& in);
		int analyze(queue<pair<int, int>>& tree, const vector<token>& tokens);
};