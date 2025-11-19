#include "lex.h"

bool Lex::isNothing(char c) {
	return c == ' ' || c == '\n';
}

bool Lex::isLetter(char c) {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Lex::isDigit(char c) {
	return c >= '0' && c <= '9';
}

/*
	returns an index of last identifier symbol
	if where is no identifier starting at given position function returns -1
	Parameters:
	- string s - input stream
	- int i - starting symbol
*/
int Lex::getIdentifierEnd(const string& s, int i) {
	if (i >= s.size() || !isLetter(s[i])) return -1;
	while (
		i + 1 < s.size() &&
		(isLetter(s[i + 1]) || isDigit(s[i + 1]) || s[i + 1] == '_')
	) ++i;
	return i;
}

/*
	returns an index of last integer symbol
	if where is no integer starting at given position function returns -1
	Parameters:
	- string s - input stream
	- int i - starting symbol
*/
int Lex::getIntegerEnd(const string& s, int i) {
	if (i >= s.size() || !isDigit(s[i])) return -1;
	while (
		i + 1 < s.size() &&
		isDigit(s[i + 1])
	) ++i;
	return i;
}

/*
	returns an index of last real symbol
	if where is no real starting at given position function returns -1
	Parameters:
	- string s - input stream
	- int i - starting symbol
*/
int Lex::getRealEnd(const string& s, int i) {
	int j = getIntegerEnd(s, i);
	if (j < 0 || j + 2 >= s.size() || s[j + 1] != '.') return -1;
	j = getIntegerEnd(s, j + 2);
	return j;
}

/*
	returns an index of last delimiter symbol
	if where is no delimiter starting at given position function returns -1
	if delimiter exists, function saves its index to parameter res
	Parameters:
	- string s - input stream
	- int i - starting symbol
	- int res - delimiter index
*/
int Lex::getDelimiterEnd(const string& s, int i, int& res) {
	for (int op = 0; op < DELIMITERS_SIZE; ++op) {
		if (i + DELIMITERS[op].size() - 1 < s.size()) {
			string dm = s.substr(i, DELIMITERS[op].size());
			if (dm == DELIMITERS[op]) {
				res = op;
				return i + DELIMITERS[op].size() - 1;
			}
		}
	}
	return -1;
}

/*
	returns an index of last keyword symbol
	if where is no keyword starting at given position function returns -1
	if keyword exists, function saves its index to parameter res
	Parameters:
	- string s - input stream
	- int i - starting symbol
	- int res - delimiter index
*/
int Lex::getKeywordEnd(const string& s, int i, int& res) {
	for (int op = 0; op < KEYWORDS_SIZE; ++op) {
		if (i + KEYWORDS[op].size() - 1 < s.size()) {
			string dm = s.substr(i, KEYWORDS[op].size());
			if (dm == KEYWORDS[op]) {
				res = op;
				return i + KEYWORDS[op].size() - 1;
			}
		}
	}
	return -1;
}


/*
	Returns matching keyword or delimiter, overwise { -1, -1 }
	Parameters:
	- string tok - token to check
*/
pair<int, int> Lex::getToken(const string& tok) {
	for (int i = 0; i < KEYWORDS_SIZE; ++i) {
		if (KEYWORDS[i] == tok) return { KEYWORD, i };
	}
	for (int i = 0; i < DELIMITERS_SIZE; ++i) {
		if (DELIMITERS[i] == tok) return { DELIMITER, i };
	}
	return { -1, -1 };
}

int Lex::analyze(string& input, vector<string>& identifiers, vector<pair<int, string>>& constants, vector<token>& tokens, vector<int>& lexPositions, vector<int>& lexLines) {
	int i = 0, j, res, line = 0;
	while (i < input.size()) {
		if (input[i] == '\n') ++line;

		if (input[i] == '{') {
			int cnt = 1, j = i + 1;
			while (cnt != 0 && j < input.size()) {
				if (input[j] == '\n') ++line;
				if (input[j] == '{') ++cnt;
				else if (input[j] == '}') --cnt;
				++j;
			}
			i = j + 1;
			continue;
		}

		j = getKeywordEnd(input, i, res);
		if (j > -1) {
			lexLines.push_back(line);
			lexPositions.push_back(i);
			tokens.push_back({ KEYWORD, res });
			i = j + 1;
			continue;
		}

		j = getDelimiterEnd(input, i, res);
		if (j > -1) {
			lexLines.push_back(line);
			lexPositions.push_back(i);
			tokens.push_back({ DELIMITER, res });
			i = j + 1;
			continue;
		}

		j = getIdentifierEnd(input, i);
		if (j > -1) {
			string val = input.substr(i, j - i + 1);
			int idx;
			auto it = find(identifiers.begin(), identifiers.end(), val);
			if (it == identifiers.end()) {
				idx = identifiers.size();
				identifiers.push_back(val);
			}
			else {
				idx = it - identifiers.begin();
			}
			lexLines.push_back(line);
			lexPositions.push_back(i);
			tokens.push_back({ IDENTIFIER, idx });
			i = j + 1;
			continue;
		}

		j = getRealEnd(input, i);
		if (j > -1) {
			string val = input.substr(i, j - i + 1);
			int idx;
			pair<int, string> a = { 1, val };
			auto it = find(constants.begin(), constants.end(), a);
			if (it == constants.end()) {
				idx = constants.size();
				constants.push_back({ 1, val });
			}
			else {
				idx = it - constants.begin();
			}
			lexLines.push_back(line);
			lexPositions.push_back(i);
			tokens.push_back({ CONSTANT, idx });
			i = j + 1;
			continue;
		}

		j = getIntegerEnd(input, i);
		if (j > -1) {
			string val = input.substr(i, j - i + 1);
			int idx;
			pair<int, string> a = { 0, val };
			auto it = find(constants.begin(), constants.end(), a);
			if (it == constants.end()) {
				idx = constants.size();
				constants.push_back({ 0, val });
			}
			else {
				idx = it - constants.begin();
			}
			lexLines.push_back(line);
			lexPositions.push_back(i);
			tokens.push_back({ CONSTANT, idx });
			i = j + 1;
			continue;
		}

		if (isNothing(input[i])) {
			++i;
			continue;
		}

		// means that where is an error at position i
		return i;
	}
	
	// -1 means that syntax analysis ended succecfuly
	return -1;
}