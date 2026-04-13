#include "SemanticAnalyzer.h"
#include <iostream>

using namespace std;

string SemanticAnalyzer::inferType(ASTNode* node) {
    if (!node) return "unknown";

    if (node->type == "Factor") {
        if (!node->children.empty()) {
            if (node->children[0]->type == "NUMBER") {
                string val = node->children[0]->value;
                if (val.find('.') != string::npos) return "float";
                return "int";
            }
            if (node->children[0]->type == "ID") {
                string idName = node->children[0]->value;
                if (symbolTable.find(idName) != symbolTable.end()) {
                    return symbolTable[idName].type;
                }
                return "unknown"; // Handled by undeclared check
            }
            if (node->children[0]->type == "LPAREN") {
                return inferType(node->children[1]); // Dive into ( Expr )
            }
        }
    }

    if (node->type == "Term") {
        if (node->children.size() == 3) { // Term OP Factor
            string type1 = inferType(node->children[0]);
            string type2 = inferType(node->children[2]);
            if (type1 == "float" || type2 == "float" || type1 == "double" || type2 == "double") return "float";
            return "int";
        }
        if (node->children.size() == 1) return inferType(node->children[0]);
    }

    if (node->type == "Expr") {
        if (node->children.size() == 3) { // Expr OP Term
            string type1 = inferType(node->children[0]);
            string type2 = inferType(node->children[2]);
            if (type1 == "float" || type2 == "float" || type1 == "double" || type2 == "double") return "float";
            return "int";
        }
        if (node->children.size() == 1) return inferType(node->children[0]);
    }

    return "unknown";
}


void SemanticAnalyzer::traverseAndCheck(ASTNode* node) {
    if (!node) return;

    // Check for declarations: Decl → TYPE ID [ NUMBER ] ;
    if (node->type == "Decl") { 
        string typeVal = node->children[0]->value;
        string idName = node->children[1]->value;
        int sizeVal = stoi(node->children[3]->value);

        // a & b: Check for duplicate variables
        if (symbolTable.find(idName) != symbolTable.end()) {
            cout << "SEMANTIC ERROR: Variable '" << idName << "' is already declared.\n";
            hasError = true;
        } else {
            symbolTable[idName] = {typeVal, sizeVal};
        }
    }

    // Check for usage in Factor -> ID | ID [ Expr ]
    if (node->type == "Factor" && !node->children.empty()) {
        if (node->children[0]->type == "ID") {
            string idName = node->children[0]->value;
            // a: Check if used variable is declared
            if (symbolTable.find(idName) == symbolTable.end()) {
                cout << "SEMANTIC ERROR: Variable '" << idName << "' used without declaration.\n";
                hasError = true;
            }
        }
    }

    // Check for Arrays in assignment: Assign -> ID [ Expr ] = Expr ;
    if (node->type == "Assign") {
        string idName = node->children[0]->value; 
        if (symbolTable.find(idName) == symbolTable.end()) {
            cout << "SEMANTIC ERROR: Assigning to variable '" << idName << "' which is not declared.\n";
            hasError = true;
        } else {
            // DEEP TYPE COMPATIBILITY CHECK
            string expectedType = symbolTable[idName].type;
            string actualType = inferType(node->children[5]); // Assign -> ID(0) [ Expr(2) ] = Expr(5) ;(6)
            
            if (expectedType == "int" && actualType == "float") {
                cout << "SEMANTIC ERROR: Type mismatch. Cannot assign value of type 'float' to 'int' array '" << idName << "'.\n";
                hasError = true;
            }
        }
    }

    // Recursively check all children paths to trace types and undeclared
    for (auto child : node->children) {
        traverseAndCheck(child);
    }
}

void SemanticAnalyzer::analyze(ASTNode* root) {
    cout << "\n--- Starting Semantic Analysis ---\n";
    traverseAndCheck(root);

    if (!hasError) {
        cout << "--- Semantic Analysis Successful! No Errors! ---\n\n";
    } else {
        cout << "--- Semantic Analysis Completed With Errors ---\n\n";
    }

    // d. Generate Symbol Table visually
    cout << "========================================\n";
    cout << "             SYMBOL TABLE               \n";
    cout << "========================================\n";
    cout << "Variable\tType\t\tSize\n";
    cout << "----------------------------------------\n";
    for (auto const& [key, val] : symbolTable) {
        cout << key << "\t\t" << val.type << "\t\t" << val.size << "\n";
    }
    cout << "========================================\n";
}
