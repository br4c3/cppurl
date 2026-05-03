#pragma once

#include <string>

enum class TokenType {
    INTEGER,
    IDENTIFIER,

    ASSIGN, // =
    PLUS, // +
    SUB, // -
    MULT, // *
    DIVI, // /

    LPAREN, // (
    RPAREN, // )
    COMMA, // ,
    NEWLINE, // \n

    PROGRAM,
    END,
    ERROR
};

struct Token {
    TokenType type;
    std::string value;
};

std::string tokenTypeToString(TokenType type);
