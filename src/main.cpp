#include <iostream>
#include <string>
#include <cctype>

enum class TokenType {
    INTEGER,
    ASSIGN,
    PLUS,
    SUB,
    MULT,
    DIVI,
    END,
    ERROR
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
public:
    Lexer(const std::string& input)
        : input(input), pos(0) {}

    Token nextToken() {
        skipWhitespace();

        if (pos >= input.size()) {
            return {TokenType::END, ""};
        }

        char current = input[pos];

        if (std::isdigit(current)) {
            return readInteger();
        }

        pos++;

        if (current == '=') return {TokenType::ASSIGN, "="};
        if (current == '+') return {TokenType::PLUS, "+"};
        if (current == '-') return {TokenType::SUB, "-"};
        if (current == '*') return {TokenType::MULT, "*"};
        if (current == '/') return {TokenType::DIVI, "/"};

        return {TokenType::ERROR, std::string(1, current)};
    }

private:
    std::string input;
    size_t pos;

    void skipWhitespace() {
        while (pos < input.size() && std::isspace(input[pos])) {
            pos++;
        }
    }

    Token readInteger() {
        std::string number;

        while (pos < input.size() && std::isdigit(input[pos])) {
            number += input[pos];
            pos++;
        }

        return {TokenType::INTEGER, number};
    }
};

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::INTEGER: return "INTEGER";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::PLUS: return "PLUS";
        case TokenType::SUB: return "SUB";
        case TokenType::MULT: return "MULT";
        case TokenType::DIVI: return "DIVI";
        case TokenType::END: return "END";
        case TokenType::ERROR: return "ERROR";
    }

    return "UNKNOWN";
}

int main() {
    std::string input;

    std::cout << "Enter expression: ";
    std::getline(std::cin, input);

    Lexer lexer(input);

    while (true) {
        Token token = lexer.nextToken();

        if (token.type == TokenType::END) {
            break;
        }

        std::cout << tokenTypeToString(token.type)
                  << " : "
                  << token.value
                  << std::endl;
    }

    return 0;
}
