#ifndef TOKENS_H
#define TOKENS_H

#include <string>

enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    OPERATOR,
    SYMBOL,
    STRING_LITERAL,
    CHAR_LITERAL,
    PREPROCESSOR,
    END_OF_FILE,
    UNKNOWN
};

inline const char* tokenTypeToString(TokenType t) {
    switch (t) {
        case TokenType::KEYWORD: return "KEYWORD";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::OPERATOR: return "OPERATOR";
        case TokenType::SYMBOL: return "SYMBOL";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL";
        case TokenType::CHAR_LITERAL: return "CHAR_LITERAL";
        case TokenType::PREPROCESSOR: return "PREPROCESSOR";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
        default: return "UNKNOWN";
    }
}

struct Token {
    TokenType type;
    std::string lexeme;
    int line; // 1-based
    int col;  // 1-based start column

    Token() : type(TokenType::UNKNOWN), lexeme(""), line(0), col(0) {}
    Token(TokenType t, const std::string &l, int ln, int c) : type(t), lexeme(l), line(ln), col(c) {}
};

#endif // TOKENS_H
