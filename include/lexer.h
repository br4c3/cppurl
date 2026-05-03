#pragma once

#include <string>
#include "token.h"

class Lexer {
public:
    Lexer(const std::string& input);

    Token nextToken();

private:
    std::string input;
    size_t pos;

    void skipWhitespaceExceptNewline();
    Token readInteger();
    Token readIdentifier();
};
