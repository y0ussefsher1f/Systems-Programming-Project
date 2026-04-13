#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "ASTNode.h"
#include <unordered_map>
#include <string>

using namespace std;

struct SymbolInfo {
    string type;
    int size;      // Array size
};

class SemanticAnalyzer {
private:
    unordered_map<string, SymbolInfo> symbolTable;
    bool hasError = false;

    void traverseAndCheck(ASTNode* node);
    string inferType(ASTNode* node);

public:
    void analyze(ASTNode* root);
};

#endif // SEMANTIC_ANALYZER_H
