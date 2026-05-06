#pragma once

#include <string>

enum class TokenType {
    INTEGER,
    IDENTIFIER,

    // Operators
    ASSIGN, // =
    PLUS, // +
    SUB, // -
    MULT, // *
    DIVI, // /

    // Data types
    TYPE_INT,
    TYPE_STRING,

    // Utils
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
