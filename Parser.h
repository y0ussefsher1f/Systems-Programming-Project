#ifndef PARSER_H
#define PARSER_H

#include "Lexer.h"
#include "ASTNode.h"
#include <vector>

using namespace std;

class Parser {
public:
    // Parse vector of tokens into an AST using Shift-Reduce Operations
    static ASTNode* parse(const vector<Token>& tokens);
};

#endif // PARSER_H
