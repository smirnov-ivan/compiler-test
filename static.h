#pragma once

#include <string>
#include "token.h"
using namespace std;

const string KEYWORDS[] = {
	"program",
	"var",
	"args",
	"begin",
	"end",
	"%",
	"!",
	"$",
	"if",
	"then",
	"for",
	"to",
	"do",
	"while",
	"else"
};

const int KEYWORDS_SIZE = sizeof(KEYWORDS) / sizeof(*KEYWORDS);

const string DELIMITERS[] = {
	"ass",
	"<>",
	"<=",
	">=",
	"=",
	"<",
	">",
	"plus",
	"minus",
	"or",
	"*",
	"/",
	"&&",
	"not",
	",",
	";",
	"(",
	")",
	":"
};

const int DELIMITERS_SIZE = sizeof(DELIMITERS) / sizeof(*DELIMITERS);