#pragma once

#include <string>
#include <unordered_map>

#include "ast.h"
#include "value.h"

class Interpreter {
public:
    void execute(ASTNode* root);

private:
    std::unordered_map<std::string, Value> variables;

    Value eval(ASTNode* node);
    Value evalIdentifier(ASTNode* node);
    Value evalAssign(ASTNode* node);
    Value evalDeclaration(ASTNode* node);
    Value evalFunctionCall(ASTNode* node);

    void printValue(const Value& value);
};
