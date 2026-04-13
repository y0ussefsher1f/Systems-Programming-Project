#include "Lexer.h"
#include "Parser.h"
#include "SemanticAnalyzer.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    // 1. Defining input source code based on Project Arrays CFG
    string code = "int my_arr[5]; \nfloat vals[10]; \nmy_arr[1] = 5 + my_arr[0] * 2;\nmy_arr[3] = 4.5 * 2;";
    
    cout << "========================================\n";
    cout << "          COMPILER EXECUTION            \n";
    cout << "========================================\n\n";
    cout << "Source Code:\n" << code << "\n\n";

    // Step 1: Lexical Analysis
    vector<Token> tokens = lexical_analyzer(code);

    // Step 2: Syntax Analysis (Parser) Outputting Right-Most Derivation backward
    ASTNode* root = Parser::parse(tokens);
    if (!root) {
        cout << "Compilation Failed at Parsing phase.\n";
        return 1;
    }

    // Write AST out to JSON automatically
    ofstream outFile("ast.json");
    if (outFile.is_open()) {
        outFile << root->toJson();
        outFile.close();
        cout << "-> Successfully generated ast.json!\n";
    }

    // Step 3: Semantic Analysis
    SemanticAnalyzer semantic;
    semantic.analyze(root);

    delete root; // Dynamic memory cleanup
    return 0;
}
