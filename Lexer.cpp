#include <iostream>
#include <vector>
#include <string>
#include <regex>

using namespace std;

#include "Lexer.h"

vector<Token> lexical_analyzer(string input) {
    vector<Token> tokens;
    
    // Regular expressions le-tadeed el tokens 
    // 1. Remove Comments (//...) 
    input = regex_replace(input, regex("//.*"), "");

    // 2. Define patterns
    vector<pair<string, string>> patterns = {
        {"TYPE",      "\\b(int|float|double)\\b"},
        {"NUMBER",    "[0-9]+(\\.[0-9]+)?"},
        {"ID",        "[a-zA-Z_][a-zA-Z0-9_]*"},
        {"ASSIGN",    "="},
        {"OP",        "[\\+\\-\\*/]"},
        {"LBRACKET",  "\\["},
        {"RBRACKET",  "\\]"},
        {"SEMICOLON", ";"},
        {"LPAREN",    "\\("},
        {"RPAREN",    "\\)"}
    };

    string pattern_str = "";
    for (auto const& p : patterns) pattern_str += "(" + p.second + ")|";
    pattern_str.pop_back();

    regex token_regex(pattern_str);
    
    // Logic el-scanning
    auto words_begin = sregex_iterator(input.begin(), input.end(), token_regex);
    auto words_end = sregex_iterator();

    for (sregex_iterator i = words_begin; i != words_end; ++i) {
        smatch match = *i;
        for (auto const& p : patterns) {
            if (match[0].str().find_first_not_of(" \t\n") == string::npos) continue; // Skip whitespaces 
            
            // Han-check anhy pattern ely et-match
            if (regex_match(match[0].str(), regex(p.second))) {
                tokens.push_back({p.first, match[0].str()});
                break;
            }
        }
    }
    return tokens;
}