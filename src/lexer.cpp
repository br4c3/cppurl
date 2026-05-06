#include "lexer.h"

#include <cctype>

Lexer::Lexer(const std::string& input)
    : input(input), pos(0) {}

Token Lexer::nextToken() {
    skipWhitespaceExceptNewline();

    if (pos >= input.size()) {
        return {TokenType::END, ""};
    }

    char current = input[pos];

    if (current == '\n') {
        pos++;
        return {TokenType::NEWLINE, "\\n"};
    }

    if (std::isdigit(static_cast<unsigned char>(current))) {
        return readInteger();
    }

    if (std::isalpha(static_cast<unsigned char>(current)) || current == '_') {
        return readIdentifier();
    }

    pos++;

    // Operators
    if (current == '=') return {TokenType::ASSIGN, "="};
    if (current == '+') return {TokenType::PLUS, "+"};
    if (current == '-') return {TokenType::SUB, "-"};
    if (current == '*') return {TokenType::MULT, "*"};
    if (current == '/') return {TokenType::DIVI, "/"};
    if (current == '(') return {TokenType::LPAREN, "("};
    if (current == ')') return {TokenType::RPAREN, ")"};
    if (current == ',') return {TokenType::COMMA, ","};

    return {TokenType::ERROR, std::string(1, current)};
}

void Lexer::skipWhitespaceExceptNewline() {
    while (pos < input.size() &&
           (input[pos] == ' ' || input[pos] == '\t' || input[pos] == '\r')) {
        pos++;
    }
}

Token Lexer::readInteger() {
    std::string number;

    while (pos < input.size() &&
           std::isdigit(static_cast<unsigned char>(input[pos]))) {
        number += input[pos];
        pos++;
    }

    return {TokenType::INTEGER, number};
}

Token Lexer::readIdentifier() {
    std::string name;

    while (pos < input.size() &&
           (std::isalnum(static_cast<unsigned char>(input[pos])) ||
            input[pos] == '_')) {
        name += input[pos];
        pos++;
    }

    if (name == "int") return {TokenType::TYPE_INT, name};
    if (name == "str") return {TokenType::TYPE_STRING, name};

    return {TokenType::IDENTIFIER, name};
}
