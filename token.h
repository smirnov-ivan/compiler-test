#pragma once

#include <string>
using namespace std;

// Token types
#define KEYWORD 0
#define DELIMITER 1
#define IDENTIFIER 2
// Types: 0 - integer, 1 - real
#define CONSTANT 3


struct token {
	int type;
	int value;
};