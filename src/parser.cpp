#include "parser.h"

#include <iostream>
#include <cstdlib>

Parser::Parser(Lexer& lexer)
    : lexer(lexer) {
    currentToken = lexer.nextToken();
}

ASTNode* Parser::parseProgram() {
    ASTNode* program = new ASTNode({TokenType::PROGRAM, "PROGRAM"});

    while (currentToken.type != TokenType::END) {
        if (currentToken.type == TokenType::NEWLINE) {
            eat(TokenType::NEWLINE);
            continue;
        }

        ASTNode* stmt = statement();
        program->children.push_back(stmt);

        if (currentToken.type == TokenType::NEWLINE) {
            eat(TokenType::NEWLINE);
        } else if (currentToken.type != TokenType::END) {
            std::cerr << "Expected newline or end, got "
                      << tokenTypeToString(currentToken.type)
                      << " : "
                      << currentToken.value
                      << std::endl;
            std::exit(1);
        }
    }

    return program;
}

void Parser::eat(TokenType expectedType) {
    if (currentToken.type == expectedType) {
        currentToken = lexer.nextToken();
    } else {
        std::cerr << "Syntax error. Expected "
                  << tokenTypeToString(expectedType)
                  << ", got "
                  << tokenTypeToString(currentToken.type)
                  << " : "
                  << currentToken.value
                  << std::endl;
        std::exit(1);
    }
}

ASTNode* Parser::statement() {
    if (currentToken.type == TokenType::TYPE_INT ||
        currentToken.type == TokenType::TYPE_STRING) {
            return declaration();
    }
    return assignment();
}

ASTNode* Parser::assignment() {
    ASTNode* left = expr();

    if (currentToken.type == TokenType::ASSIGN) {
        if (left->token.type != TokenType::IDENTIFIER || !left->children.empty()) {
            std::cerr << "Left side of assignment must be a variable."
                      << std::endl;
            std::exit(1);
        }

        Token op = currentToken;
        eat(TokenType::ASSIGN);

        ASTNode* right = assignment();

        ASTNode* node = new ASTNode(op);
        node->children.push_back(left);
        node->children.push_back(right);

        return node;
    }

    return left;
}

ASTNode* Parser::declaration() {
    Token typeToken = currentToken;

    if (currentToken.type == TokenType::TYPE_INT) {
        eat(TokenType::TYPE_INT);
    } else if (currentToken.type == TokenType::TYPE_STRING) {
        eat(TokenType::TYPE_STRING);
    } else {
        std::cerr << "Expected type, got "
                  << tokenTypeToString(currentToken.type)
                  << std::endl;
        std::exit(1);
    }

    Token nameToken = currentToken;
    eat(TokenType::IDENTIFIER);
    eat(TokenType::ASSIGN);

    ASTNode* valueNode = assignment();

    ASTNode* node = new ASTNode(typeToken);
    node->children.push_back(new ASTNode(nameToken));
    node->children.push_back(valueNode);

    return node;
}

ASTNode* Parser::expr() {
    ASTNode* node = term();

    while (currentToken.type == TokenType::PLUS ||
           currentToken.type == TokenType::SUB) {
        Token op = currentToken;
        eat(op.type);

        ASTNode* right = term();

        ASTNode* parent = new ASTNode(op);
        parent->children.push_back(node);
        parent->children.push_back(right);

        node = parent;
    }

    return node;
}

ASTNode* Parser::term() {
    ASTNode* node = factor();

    while (currentToken.type == TokenType::MULT ||
           currentToken.type == TokenType::DIVI) {
        Token op = currentToken;
        eat(op.type);

        ASTNode* right = factor();

        ASTNode* parent = new ASTNode(op);
        parent->children.push_back(node);
        parent->children.push_back(right);

        node = parent;
    }

    return node;
}

ASTNode* Parser::factor() {
    Token token = currentToken;

    if (token.type == TokenType::INTEGER) {
        eat(TokenType::INTEGER);
        return new ASTNode(token);
    }

    if (token.type == TokenType::IDENTIFIER) {
        eat(TokenType::IDENTIFIER);

        if (currentToken.type == TokenType::LPAREN) {
            ASTNode* funcNode = new ASTNode(token);

            eat(TokenType::LPAREN);

            if (currentToken.type != TokenType::RPAREN) {
                funcNode->children.push_back(assignment());

                while (currentToken.type == TokenType::COMMA) {
                    eat(TokenType::COMMA);
                    funcNode->children.push_back(assignment());
                }
            }

            eat(TokenType::RPAREN);
            return funcNode;
        }

        return new ASTNode(token);
    }

    if (token.type == TokenType::LPAREN) {
        eat(TokenType::LPAREN);
        ASTNode* node = assignment();
        eat(TokenType::RPAREN);
        return node;
    }

    std::cerr << "Unexpected token in factor: "
              << tokenTypeToString(token.type)
              << " : "
              << token.value
              << std::endl;
    std::exit(1);
}
