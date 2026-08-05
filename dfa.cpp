#include "dfa.h"
#include <cctype>
#include <unordered_set>

bool DFA::isKeyword(const std::string &s) {
    static const std::unordered_set<std::string> keywords = {
        "auto","break","case","char","const","continue","default","do","double",
        "else","enum","extern","float","for","goto","if","int","long","register",
        "return","short","signed","sizeof","static","struct","switch","typedef",
        "union","unsigned","void","volatile","while","class","public","private",
        "protected","namespace","using","true","false","bool","new","delete"
    };
    return keywords.count(s) > 0;
}

bool DFA::isIdentifierStart(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool DFA::isIdentifierPart(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

bool DFA::isDigit(char c) {
    return std::isdigit(static_cast<unsigned char>(c));
}

bool DFA::isOperatorChar(char c) {
    static const std::string ops = "+-*/%=<>&|!^~";
    return ops.find(c) != std::string::npos;
}

bool DFA::isSymbolChar(char c) {
    static const std::string syms = "();,{}[]:.?#";
    return syms.find(c) != std::string::npos;
}
