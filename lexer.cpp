#include "lexer.h"
#include "dfa.h"
#include <fstream>
#include <iostream>
#include <cctype>
#include <unordered_set>

// --- constructors ---------------------------------------------------------
Lexer::Lexer(const std::string &filename) : pos(0), line(1), col(1) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) {
        std::cerr << "Error: cannot open file: " << filename << "\n";
        source = "";
        return;
    }
    source.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

Lexer::Lexer(std::string &&text, bool /*from_text_flag*/) : source(std::move(text)), pos(0), line(1), col(1) {}

// --- helpers --------------------------------------------------------------
char Lexer::peek() const {
    if (pos >= source.size()) return '\0';
    return source[pos];
}

char Lexer::get() {
    if (pos >= source.size()) return '\0';
    char c = source[pos++];
    if (c == '\n') {
        line++;
        col = 1;
    } else {
        col++;
    }
    return c;
}

bool Lexer::eof() const {
    return pos >= source.size();
}

void Lexer::skipWhitespaceExceptNewline() {
    while (!eof()) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\r') {
            get();
        } else break;
    }
}

// --- token readers --------------------------------------------------------
Token Lexer::readNumber() {
    int tokLine = line;
    int tokCol = col;
    std::string lexeme;
    // integer or decimal (basic)
    while (!eof() && DFA::isDigit(peek())) lexeme.push_back(get());
    if (peek() == '.') {
        lexeme.push_back(get());
        while (!eof() && DFA::isDigit(peek())) lexeme.push_back(get());
    }
    return Token(TokenType::NUMBER, lexeme, tokLine, tokCol);
}

Token Lexer::readIdentifierOrKeyword() {
    int tokLine = line;
    int tokCol = col;
    std::string lexeme;
    while (!eof() && DFA::isIdentifierPart(peek())) lexeme.push_back(get());
    if (DFA::isKeyword(lexeme)) return Token(TokenType::KEYWORD, lexeme, tokLine, tokCol);
    return Token(TokenType::IDENTIFIER, lexeme, tokLine, tokCol);
}

Token Lexer::readStringLiteral() {
    int tokLine = line;
    int tokCol = col;
    std::string lexeme;
    // consume opening "
    lexeme.push_back(get());
    while (!eof()) {
        char c = get();
        lexeme.push_back(c);
        if (c == '\\') {
            if (!eof()) lexeme.push_back(get()); // escaped char
        } else if (c == '"') {
            break;
        }
    }
    return Token(TokenType::STRING_LITERAL, lexeme, tokLine, tokCol);
}

Token Lexer::readCharLiteral() {
    int tokLine = line;
    int tokCol = col;
    std::string lexeme;
    lexeme.push_back(get()); // opening '
    while (!eof()) {
        char c = get();
        lexeme.push_back(c);
        if (c == '\\') {
            if (!eof()) lexeme.push_back(get());
        } else if (c == '\'') {
            break;
        }
    }
    return Token(TokenType::CHAR_LITERAL, lexeme, tokLine, tokCol);
}

/*Token Lexer::readCommentLine() {
    int tokLine = line;
    int tokCol = col;
    std::string lexeme;
    // assume starting with '/', next is '/'
    lexeme.push_back(get()); // '/'
    if (!eof() && peek() == '/') lexeme.push_back(get());
    // read rest of line (until newline or EOF), include no trailing '\n'
    while (!eof() && peek() != '\n') lexeme.push_back(get());
    // do not consume newline here; caller will handle it in main loop (but get() for newline will increase line)
    return Token(TokenType::COMMENT, lexeme, tokLine, tokCol);
}*/

Token Lexer::readOperatorOrSymbol() {
    int tokLine = line;
    int tokCol = col;
    std::string lexeme;

    // Try to form two-character operators first (e.g., ==, !=, <=, >=, ++, --, +=, -=)
    char first = get();
    lexeme.push_back(first);
    char second = peek();
    if (second != '\0') {
        std::string two;
        two.push_back(first);
        two.push_back(second);
        static const std::unordered_set<std::string> twoOps = {
            "==","!=","<=",">=","&&","||","++","--","+=","-=","*=","/=","%=","<<",">>"
        };
        if (twoOps.count(two)) {
            lexeme.push_back(get()); // consume second
            return Token(TokenType::OPERATOR, lexeme, tokLine, tokCol);
        }
    }

    // If first char is operator char -> OPERATOR
    if (DFA::isOperatorChar(first)) {
        return Token(TokenType::OPERATOR, lexeme, tokLine, tokCol);
    }

    // If symbol -> SYMBOL
    if (DFA::isSymbolChar(first)) {
        return Token(TokenType::SYMBOL, lexeme, tokLine, tokCol);
    }

    // fallback
    return Token(TokenType::UNKNOWN, lexeme, tokLine, tokCol);
}

// --- main tokenizer ------------------------------------------------------
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    pos = 0;
    line = 1;
    col = 1;

    while (!eof()) {
        skipWhitespaceExceptNewline();

        if (eof()) break;
        char c = peek();

        // handle newline explicitly 
        if (c == '\n') {
            get(); 
            continue;
        }

        // preprocessor (# at start of token)
        if (c == '#') {
            int tokLine = line; int tokCol = col;
            std::string lexeme;
            lexeme.push_back(get()); // '#'
            // read until newline or EOF
            while (!eof() && peek() != '\n') lexeme.push_back(get());
            tokens.emplace_back(TokenType::PREPROCESSOR, lexeme, tokLine, tokCol);
            continue;
        }

        // string literal
        if (c == '"') {
            Token t = readStringLiteral();
            tokens.push_back(t);
            continue;
        }

        // char literal
        if (c == '\'') {
            Token t = readCharLiteral();
            tokens.push_back(t);
            continue;
        }

        // identifier or keyword
        if (DFA::isIdentifierStart(c)) {
            Token t = readIdentifierOrKeyword();
            tokens.push_back(t);
            continue;
        }

        // number
        if (DFA::isDigit(c)) {
            Token t = readNumber();
            tokens.push_back(t);
            continue;
        }

        // operator or symbol (or unknown)
        Token t = readOperatorOrSymbol();
        tokens.push_back(t);
    }

    tokens.emplace_back(TokenType::END_OF_FILE, "", line, col);
    return tokens;
}
