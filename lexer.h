#ifndef LEXER_H
#define LEXER_H

#include "tokens.h"
#include <string>
#include <vector>

class Lexer {
public:
    explicit Lexer(const std::string &filename);
    explicit Lexer(std::string &&text, bool from_text_flag); // alternate constructor (if needed)
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t pos;
    int line;
    int col;

    char peek() const;
    char get();
    bool eof() const;

    void skipWhitespaceExceptNewline();
    Token readNumber();
    Token readIdentifierOrKeyword();
    Token readStringLiteral();
    Token readCharLiteral();
    Token readOperatorOrSymbol();
};

#endif // LEXER_H
