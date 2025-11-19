#include "file.h"

File::File(const string& path, Lex* lexer, Syntax* syntaxer) {
	this->lexer = lexer;
	this->syntaxer = syntaxer;
	ifstream file(path);
	if (!file.is_open()) {
		cout << "[INTERNAL ERROR] Can't open program file";
		throw;
	}
	char ch;
	while (file.get(ch)) {
		if (ch == '	') ch = ' ';
		program.push_back(ch);
	}
	file.close();
	if (!program.size()) {
		cout << "[ERROR] Empty file given";
		throw;
	}
	int ret = lexer->analyze(program, identifiers, constants, tokens, lexPositions, lexLines);
	if (ret > -1) {
		cout << "[LEXICAL ERROR] Undefined lexem at:\n"
			<< program.substr(ret, (program.size() - ret > ERROR_PREVIEW ? ERROR_PREVIEW : program.size() - ret))
			<< "\n^\nPosition: " << ret;
		throw;
	}
	/*for (auto tok : tokens) {
		cout << "(" << tok.type << ", " << tok.value << ")\n";
	}*/
	ret = syntaxer->analyze(rpn, tokens);
	if (ret > -1) {
		string type;
		if (ret == tokens.size()) --ret;
		if (tokens[ret].type == 0) type = "unexpected keyword";
		else if (tokens[ret].type == 1) type = "unexpected delimiter";
		else if (tokens[ret].type == 2) type = "unexpected identifier";
		else type = "unexpected constant";
		cout << "[SYNTAX ERROR] Syntax error: " << type << "\n\n";
		printError(lexPositions[ret], lexLines[ret]);
		cout << '\n';
		throw;
	}
}

void File::printError(int position, int line) {
	++position;
	cout << "   ";
	for (int i = 0; i < (position - ERROR_PREVIEW < 0 ? position : ERROR_PREVIEW); ++i) cout << ' ';
	string ln = program.substr(max(0, position - ERROR_PREVIEW), (program.size() - position > ERROR_PREVIEW ? ERROR_PREVIEW : program.size() - position) + position - max(0, position - ERROR_PREVIEW));
	for (int i = 0; i < ln.size(); ++i) if (ln[i] == '\n') ln[i] = ' ';
	cout << ". \n" << (line + 1) << " | " << ln << (program.size() - position > ERROR_PREVIEW ? "..." : "");
}

