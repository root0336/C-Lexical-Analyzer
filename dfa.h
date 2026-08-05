#ifndef DFA_H
#define DFA_H

#include <string>

class DFA {
public:
    static bool isKeyword(const std::string &s);
    static bool isIdentifierStart(char c);
    static bool isIdentifierPart(char c);
    static bool isDigit(char c);
    static bool isOperatorChar(char c);
    static bool isSymbolChar(char c);
};

#endif // DFA_H
