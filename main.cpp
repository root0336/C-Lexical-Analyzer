#include "lexer.h"
#include "tokens.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <sstream>

static std::string readFileToString(const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return std::string();
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char* argv[]) {
    std::string filename = "sample_input.c";
    if (argc >= 2) filename = argv[1];

    std::string content = readFileToString(filename);
    if (content.empty()) {
        std::cerr << "Warning: file empty or cannot open: " << filename << "\n";
    }

    Lexer lexer(filename);
    
    auto tokens = lexer.tokenize();

    std::cout << std::left << std::setw(18) << "Token Type"
              << std::setw(40) << "Lexeme"
              << "Position\n";
    std::cout << std::string(80, '-') << "\n";

    for (const auto &t : tokens) {
        if (t.type == TokenType::END_OF_FILE) continue;
        std::string lex = t.lexeme;
        
        for (char &ch : lex) if (ch == '\n') ch = ' ';
        std::cout << std::left << std::setw(18) << tokenTypeToString(t.type)
                  << std::setw(40) << lex
                  << t.line << ":" << t.col << "\n";
    }

    return 0;
}
