#include "Parser.h"
#include <iostream>

using namespace std;

// Helper to safely check stack suffixes
bool isSuffix(const vector<ASTNode*>& stack, const vector<string>& suffix) {
    if (stack.size() < suffix.size()) return false;
    int start = stack.size() - suffix.size();
    for (size_t i = 0; i < suffix.size(); i++) {
        if (stack[start + i]->type != suffix[i]) return false;
    }
    return true;
}

// Perform reductions (Reverse of Right-Most Derivation)
bool tryReduce(vector<ASTNode*>& stack, string lookahead) {
    int n = stack.size();

    // 4: Decl → TYPE ID [ NUMBER ] ;
    if (isSuffix(stack, {"TYPE", "ID", "LBRACKET", "NUMBER", "RBRACKET", "SEMICOLON"})) {
        ASTNode* node = new ASTNode("Decl");
        for(int i=6; i>0; i--) node->addChild(stack[n-i]);
        stack.erase(stack.end() - 6, stack.end());
        stack.push_back(node);
        cout << "Reduce: TYPE ID [ NUMBER ] ;  ->  Decl\n";
        return true;
    }

    // 5: Assign → ID [ Expr ] = Expr ;
    if (isSuffix(stack, {"ID", "LBRACKET", "Expr", "RBRACKET", "ASSIGN", "Expr", "SEMICOLON"})) {
        ASTNode* node = new ASTNode("Assign");
        for(int i=7; i>0; i--) node->addChild(stack[n-i]);
        stack.erase(stack.end() - 7, stack.end());
        stack.push_back(node);
        cout << "Reduce: ID [ Expr ] = Expr ;  ->  Assign\n";
        return true;
    }

    // 3: Stmt → Decl | Assign
    if (isSuffix(stack, {"Decl"})) {
        ASTNode* node = new ASTNode("Stmt");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: Decl  ->  Stmt\n";
        return true;
    }
    if (isSuffix(stack, {"Assign"})) {
        ASTNode* node = new ASTNode("Stmt");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: Assign  ->  Stmt\n";
        return true;
    }

    // 8: Factor → ( Expr ) | NUMBER | ID | ID [ Expr ]
    if (isSuffix(stack, {"ID", "LBRACKET", "Expr", "RBRACKET"})) {
        // Prevent reducing to Factor if this is the LHS of Assign statement
        if (lookahead != "ASSIGN") {
            ASTNode* node = new ASTNode("Factor");
            for(int i=4; i>0; i--) node->addChild(stack[n-i]);
            stack.erase(stack.end() - 4, stack.end());
            stack.push_back(node);
            cout << "Reduce: ID [ Expr ]  ->  Factor\n";
            return true;
        }
    }
    if (isSuffix(stack, {"LPAREN", "Expr", "RPAREN"})) {
        ASTNode* node = new ASTNode("Factor");
        for(int i=3; i>0; i--) node->addChild(stack[n-i]);
        stack.erase(stack.end() - 3, stack.end());
        stack.push_back(node);
        cout << "Reduce: ( Expr )  ->  Factor\n";
        return true;
    }
    // ID -> Factor (Only if we are not looking at [ )
    if (isSuffix(stack, {"ID"}) && lookahead != "LBRACKET" && lookahead != "ASSIGN") {
        // Wait! We can't reduce ID to Factor if it's "TYPE ID" (Decl)
        if (n >= 2 && stack[n-2]->type == "TYPE") return false;

        ASTNode* node = new ASTNode("Factor");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: ID  ->  Factor\n";
        return true;
    }
    if (isSuffix(stack, {"NUMBER"})) {
        // Prevent reducing in `TYPE ID [ NUMBER ]`
        if (n >= 4 && stack[n-4]->type == "TYPE" && stack[n-3]->type == "ID" && stack[n-2]->type == "LBRACKET") return false;
        
        ASTNode* node = new ASTNode("Factor");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: NUMBER  ->  Factor\n";
        return true;
    }

    // 7: Term → Term * Factor | Term / Factor | Factor
    if (isSuffix(stack, {"Term", "OP", "Factor"})) {
        // Check if OP is * or /
        string opVal = stack[n-2]->value;
        if (opVal == "*" || opVal == "/") {
            ASTNode* node = new ASTNode("Term");
            for(int i=3; i>0; i--) node->addChild(stack[n-i]);
            stack.erase(stack.end() - 3, stack.end());
            stack.push_back(node);
            cout << "Reduce: Term " << opVal << " Factor  ->  Term\n";
            return true;
        }
    }
    if (isSuffix(stack, {"Factor"})) {
        // Reduce to term
        ASTNode* node = new ASTNode("Term");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: Factor  ->  Term\n";
        return true;
    }

    // 6: Expr → Expr + Term | Expr - Term | Term
    if (isSuffix(stack, {"Expr", "OP", "Term"})) {
        // Check if OP is + or -
        string opVal = stack[n-2]->value;
        if (opVal == "+" || opVal == "-") {
             // Only reduce if lookahead is not * or / (Precedence)
            if (lookahead != "OP_MULT_DIV") { 
                ASTNode* node = new ASTNode("Expr");
                for(int i=3; i>0; i--) node->addChild(stack[n-i]);
                stack.erase(stack.end() - 3, stack.end());
                stack.push_back(node);
                cout << "Reduce: Expr " << opVal << " Term  ->  Expr\n";
                return true;
            }
        }
    }
    if (isSuffix(stack, {"Term"})) {
        // Only reduce Term to Expr if lookahead isn't * or /
        if (lookahead != "OP_MULT_DIV") {
            ASTNode* node = new ASTNode("Expr");
            node->addChild(stack[n-1]);
            stack.pop_back();
            stack.push_back(node);
            cout << "Reduce: Term  ->  Expr\n";
            return true;
        }
    }

    // 2: StmtList → Stmt StmtList (Right recursion according to CFG)
    // We only reduce Stmt to StmtList if it is the LAST statement (EOF)
    // Then Stmt StmtList collapses backwards right-to-left!
    if (isSuffix(stack, {"Stmt", "StmtList"})) {
        ASTNode* node = new ASTNode("StmtList");
        node->addChild(stack[n-2]);
        node->addChild(stack[n-1]);
        stack.erase(stack.end() - 2, stack.end());
        stack.push_back(node);
        cout << "Reduce: Stmt StmtList  ->  StmtList\n";
        return true;
    }
    if (isSuffix(stack, {"Stmt"}) && lookahead == "EOF") {
        ASTNode* node = new ASTNode("StmtList");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: Stmt  ->  StmtList\n";
        return true;
    }

    // 1: P → StmtList
    if (isSuffix(stack, {"StmtList"}) && lookahead == "EOF") {
        ASTNode* node = new ASTNode("P");
        node->addChild(stack[n-1]);
        stack.pop_back();
        stack.push_back(node);
        cout << "Reduce: StmtList  ->  P\n";
        return true;
    }

    return false;
}

ASTNode* Parser::parse(const vector<Token>& tokens) {
    vector<ASTNode*> stack;
    
    cout << "\n--- Starting Syntax Analysis (Shift-Reduce) ---\n";
    for (size_t i = 0; i < tokens.size(); i++) {
        // Determine lookahead
        string lookahead = "EOF";
        if (i + 1 < tokens.size()) {
            lookahead = tokens[i+1].type;
            if (lookahead == "OP" && (tokens[i+1].value == "*" || tokens[i+1].value == "/")) {
                lookahead = "OP_MULT_DIV";
            }
        }

        // 1. SHIFT
        stack.push_back(new ASTNode(tokens[i].type, tokens[i].value));
        cout << "Shift: " << tokens[i].type << " (" << tokens[i].value << ")\n";

        // 2. REDUCE (Keep reducing as long as possible)
        while (tryReduce(stack, lookahead)) {
            // Re-evaluating lookahead isn't needed here, as the input stream hasn't shifted
        }
    }

    // Final reductions with EOF
    while (tryReduce(stack, "EOF")) {}

    if (stack.size() == 1 && stack[0]->type == "P") {
        cout << "--- Syntax Analysis Successful! ---\n";
        return stack[0]; // Return the root AST Node
    } else {
        cout << "--- Syntax Error! Could not reduce to P. Remaining stack: ---\n";
        for (auto node : stack) cout << node->type << " ";
        cout << "\n";
        return nullptr;
    }
}
