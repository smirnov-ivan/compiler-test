#include "syntax.h"

int Syntax::tokenToId(token t) {
	int id = 0;
	if (t.type > 0) id += KEYWORDS_SIZE;
	if (t.type > 1) id += DELIMITERS_SIZE;
	if (t.type < 2) id += t.value;
	if (t.type == 3) id += 1;
	else if (t.type == 4) id += 2;
	else if (t.type == 5) id += 3;
	return id;
}

bool Syntax::areTokensEqual(const pair<int, int>& a, const pair<int, int>& b) {
	if (a.first != b.first) return 0;
	if (a.first == KEYWORD || a.first == DELIMITER) return a.second == b.second;
	return 1;
}

int Syntax::loadTable(ifstream& in) {
	table.clear();
	int n;
	in >> n;
	for (int i = 0; i < n; ++i) {
		int m, nterm;
		string tok;
		in >> m >> tok >> nterm;

		pair<int, int> lexem = lexer.getToken(tok);
		if (lexem.first == -1 && tok == "id") lexem = { IDENTIFIER, -1 };
		else if (lexem.first == -1 && tok == "const") lexem = { CONSTANT, -1 };
		else if (lexem.first == -1)
			return i;

		int lexemId = tokenToId({ lexem.first, lexem.second });
		if (m == 0) table[lexemId][nterm].push_back({ -2, -2 });
		else for (int j = 0; j < m; ++j) {
			in >> tok;
			if (tok[0] == '@') {
				tok.erase(0, 1);
				table[lexemId][nterm].push_back({ -1, stoi(tok) });
			}
			else {
				lexem = lexer.getToken(tok);
				if (lexem.first == -1 && tok == "id") lexem = { IDENTIFIER, -1 };
				else if (lexem.first == -1 && tok == "const") lexem = { CONSTANT, -1 };
				else if (lexem.first == -1)
					return i;
				table[lexemId][nterm].push_back(lexem);
			}
		}
	}
	return -1;
}

int Syntax::analyze(queue<pair<int, int>>& tree, const vector<token>& tokens) {
	int i = 0;
	while (st.size()) st.pop();
	st.push({ -1, 0 });
	while (st.size() && i < tokens.size()) {
		pair<int, int> curr = st.top(), tok = { tokens[i].type, tokens[i].value };
		if (curr.first == -1) {
			int tokId = tokenToId(tokens[i]);
			if (table[tokId][curr.second].size()) {
				st.pop();
				if (table[tokId][curr.second][0].first != -2)
				for (int j = table[tokId][curr.second].size() - 1; j >= 0; --j) {
					st.push(table[tokId][curr.second][j]);
				}
			}
			else return i; // no rule
		}
		else if (areTokensEqual(curr, tok)) {
			st.pop();
			++i;
		}
		else return i; // not matching terminals
	}
	if (i < tokens.size() || st.size()) return i;
	return -1;
}