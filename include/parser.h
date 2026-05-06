#pragma once

#include "lexer.h"
#include "ast.h"

class Parser {
public:
    Parser(Lexer& lexer);

    ASTNode* parseProgram();

private:
    Lexer& lexer;
    Token currentToken;

    void eat(TokenType expectedType);

    ASTNode* statement();
    ASTNode* assignment();
    ASTNode* declaration();
    ASTNode* expr();
    ASTNode* term();
    ASTNode* factor();
};
