#ifndef ASTNODE_H
#define ASTNODE_H

#include <string>
#include <vector>

using namespace std;

class ASTNode {
public:
    string type;      // The grammar rule (e.g. "Decl", "Expr", "NUMBER")
    string value;     // The actual token value if applicable
    vector<ASTNode*> children; // Abstract Syntax Tree children

    // Constructor
    ASTNode(string t, string v = "") : type(t), value(v) {}

    // Destructor to clean up tree
    ~ASTNode() {
        for (auto child : children) {
            delete child;
        }
    }

    void addChild(ASTNode* child) {
        children.push_back(child);
    }
    
    // JSON generation function
    string toJson(int indent = 0) {
        string ind(indent, ' ');
        string json = ind + "{\n";
        json += ind + "  \"type\": \"" + type + "\"";
        if (!value.empty()) {
            json += ",\n" + ind + "  \"value\": \"" + value + "\"";
        }
        if (!children.empty()) {
            json += ",\n" + ind + "  \"children\": [\n";
            for (size_t i = 0; i < children.size(); ++i) {
                json += children[i]->toJson(indent + 4);
                if (i < children.size() - 1) json += ",";
                json += "\n";
            }
            json += ind + "  ]\n";
        } else {
            json += "\n";
        }
        json += ind + "}";
        return json;
    }
};

#endif // ASTNODE_H
