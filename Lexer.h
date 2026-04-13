#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

using namespace std;

// Token structure
struct Token {
    string type;
    string value;
};

// Function declaration
vector<Token> lexical_analyzer(string input);

#endif // LEXER_H
