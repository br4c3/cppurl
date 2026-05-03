#include "interpreter.h"

#include <iostream>
#include <cstdlib>

void Interpreter::execute(ASTNode* root) {
    if (root->token.type != TokenType::PROGRAM) {
        eval(root);
        return;
    }

    for (ASTNode* stmt : root->children) {
        eval(stmt);
    }
}

int Interpreter::eval(ASTNode* node) {
    switch (node->token.type) {
        case TokenType::INTEGER:
            return std::stoi(node->token.value);

        case TokenType::IDENTIFIER:
            return evalIdentifier(node);

        case TokenType::ASSIGN:
            return evalAssign(node);

        case TokenType::PLUS:
            return eval(node->children[0]) + eval(node->children[1]);

        case TokenType::SUB:
            return eval(node->children[0]) - eval(node->children[1]);

        case TokenType::MULT:
            return eval(node->children[0]) * eval(node->children[1]);

        case TokenType::DIVI: {
            int right = eval(node->children[1]);

            if (right == 0) {
                std::cerr << "Runtime error: division by zero."
                          << std::endl;
                std::exit(1);
            }

            return eval(node->children[0]) / right;
        }

        default:
            std::cerr << "Runtime error: cannot evaluate "
                      << tokenTypeToString(node->token.type)
                      << std::endl;
            std::exit(1);
    }
}

int Interpreter::evalIdentifier(ASTNode* node) {
    if (!node->children.empty()) {
        return evalFunctionCall(node);
    }

    const std::string& name = node->token.value;

    if (variables.find(name) == variables.end()) {
        std::cerr << "Runtime error: undefined variable '"
                  << name
                  << "'."
                  << std::endl;
        std::exit(1);
    }

    return variables[name];
}

int Interpreter::evalAssign(ASTNode* node) {
    std::string name = node->children[0]->token.value;
    int value = eval(node->children[1]);

    variables[name] = value;

    return value;
}

int Interpreter::evalFunctionCall(ASTNode* node) {
    const std::string& funcName = node->token.value;

    if (funcName == "print") {
        if (node->children.size() != 1) {
            std::cerr << "Runtime error: print() expects 1 argument."
                      << std::endl;
            std::exit(1);
        }

        int value = eval(node->children[0]);
        std::cout << value << std::endl;
        return value;
    }

    if (funcName == "add") {
        if (node->children.size() != 2) {
            std::cerr << "Runtime error: add() expects 2 arguments."
                      << std::endl;
            std::exit(1);
        }

        return eval(node->children[0]) + eval(node->children[1]);
    }

    if (funcName == "sub") {
        if (node->children.size() != 2) {
            std::cerr << "Runtime error: sub() expects 2 arguments."
                      << std::endl;
            std::exit(1);
        }

        return eval(node->children[0]) - eval(node->children[1]);
    }

    std::cerr << "Runtime error: unknown function '"
              << funcName
              << "'."
              << std::endl;
    std::exit(1);
}
