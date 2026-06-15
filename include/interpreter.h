#pragma once

#include <string>
#include <unordered_map>
#include <functional>

#include "ast.h"
#include "value.h"
#include "variable.h"

using NativeFunction = std::function<Value(const std::vector<Value>&)>;

class Interpreter {
public:
    Interpreter();

    void execute(ASTNode* root);

private:
    std::unordered_map<std::string, Variable> variables;

    std::unordered_map<std::string, NativeFunction> functions;

    Value eval(ASTNode* node);
    Value evalIdentifier(ASTNode* node);
    Value evalAssign(ASTNode* node);
    Value evalDeclaration(ASTNode* node);
    Value evalFunctionCall(ASTNode* node);

    void printValue(const Value& value);
};
