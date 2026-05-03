#pragma once

#include <string>
#include <unordered_map>

#include "ast.h"

class Interpreter {
public:
    void execute(ASTNode* root);

private:
    std::unordered_map<std::string, int> variables;

    int eval(ASTNode* node);
    int evalIdentifier(ASTNode* node);
    int evalAssign(ASTNode* node);
    int evalFunctionCall(ASTNode* node);
};
