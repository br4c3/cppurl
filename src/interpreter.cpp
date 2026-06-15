#include "interpreter.h"

#include <iostream>
#include <cstdlib>

Interpreter::Interpreter() {
    functions["print"] = [this](const std::vector<Value>& args) -> Value {
        if (args.size() != 1) {
            std::cerr << "print() expects 1 arguments."
                      << std::endl;
            std::exit(1);
        }

        printValue(args[0]);

        return args[0];
    };

    functions["add"] = [](const std::vector<Value> & args) -> Value {
        if (args.size() != 2) {
            std::cerr << "add() expects 2 arguments."
                      << std::endl;
            std::exit(1);
        }

        return Value::makeInt(
            args[0].intValue + args[1].intValue
        );
    };
}

void Interpreter::execute(ASTNode* root) {
    if (root->token.type != TokenType::PROGRAM) {
        eval(root);
        return;
    }

    for (ASTNode* stmt : root->children) {
        eval(stmt);
    }
}

Value Interpreter::eval(ASTNode* node) {
    switch (node->token.type) {
        case TokenType::INTEGER:
            return Value::makeInt(std::stoi(node->token.value));

        case TokenType::IDENTIFIER:
            return evalIdentifier(node);

        case TokenType::ASSIGN:
            return evalAssign(node);

        case TokenType::TYPE_INT:
        case TokenType::TYPE_STRING:
            return evalDeclaration(node);

        case TokenType::PLUS: {
            Value left = eval(node->children[0]);
            Value right = eval(node->children[1]);

            if (left.type == ValueType::INT && right.type == ValueType::INT) {
                return Value::makeInt(left.intValue + right.intValue);
            }

            if (left.type == ValueType::STRING && right.type == ValueType::STRING) {
                return Value::makeString(left.stringValue + right.stringValue);
            }

            std::cerr << "Runtime error: invalid types for +." << std::endl;
            std::exit(1);
        }

        case TokenType::SUB: {
            Value left = eval(node->children[0]);
            Value right = eval(node->children[1]);

            if (left.type != ValueType::INT || right.type != ValueType::INT) {
                std::cerr << "Runtime error: - only supports int." << std::endl;
                std::exit(1);
            }

            return Value::makeInt(left.intValue - right.intValue);
        }

        case TokenType::MULT: {
            Value left = eval(node->children[0]);
            Value right = eval(node->children[1]);

            if (left.type != ValueType::INT || right.type != ValueType::INT) {
                std::cerr << "Runtime error: * only supports int." << std::endl;
                std::exit(1);
            }

            return Value::makeInt(left.intValue * right.intValue);
        }

        case TokenType::DIVI: {
            Value left = eval(node->children[0]);
            Value right = eval(node->children[1]);

            if (left.type != ValueType::INT || right.type != ValueType::INT) {
                std::cerr << "Runtime error: / only supports int." << std::endl;
                std::exit(1);
            }

            if (right.intValue == 0) {
                std::cerr << "Runtime error: division by zero." << std::endl;
                std::exit(1);
            }

            return Value::makeInt(left.intValue / right.intValue);
        }

        default:
            std::cerr << "Runtime error: cannot evaluate "
                      << tokenTypeToString(node->token.type)
                      << std::endl;
            std::exit(1);
    }
}

Value Interpreter::evalIdentifier(ASTNode* node) {
    if (!node->children.empty()) {
        return evalFunctionCall(node);
    }

    const std::string& name = node->token.value;

    auto it = variables.find(name);
    if (it == variables.end()) {
        std::cerr << "Runtime error: undefined variable '"
                  << name << "'." << std::endl;
        std::exit(1);
    }

    return it->second.value;
}

Value Interpreter::evalAssign(ASTNode* node) {
    std::string name = node->children[0]->token.value;

    auto it = variables.find(name);
    if (it == variables.end()) {
        std::cerr << "Runtime error: variable '"
                  << name
                  << "' is not declared."
                  << std::endl;
        std::exit(1);
    }

    Value value = eval(node->children[1]);

    if (it->second.type != value.type) {
        std::cerr << "Runtime error: type mismatch in assignment to '"
                  << name << "'." << std::endl;
        std::exit(1);
    }

    it->second.value = value;
    return value;
}

Value Interpreter::evalDeclaration(ASTNode* node) {
    std::string name = node->children[0]->token.value;

    if (variables.find(name) != variables.end()) {
        std::cerr << "Runtime error: variable '"
                  << name
                  << "' is already declared."
                  << std::endl;
        std::exit(1);
    }

    Value value = eval(node->children[1]);

    Variable var;

    if (node->token.type == TokenType::TYPE_INT) {
        if (value.type != ValueType::INT) {
            std::cerr << "Runtime error: expected int." << std::endl;
            std::exit(1);
        }

        var.type = ValueType::INT;
    } else if (node->token.type == TokenType::TYPE_STRING) {
        if (value.type != ValueType::STRING) {
            std::cerr << "Runtime error: expected string." << std::endl;
            std::exit(1);
        }

        var.type = ValueType::STRING;
    }

    var.value = value;
    variables[name] = var;

    return value;
}

Value Interpreter::evalFunctionCall(ASTNode* node) {
    const std::string& funcName = node->token.value;

    auto it = functions.find(funcName);

    if (it == functions.end()) {
        std::cerr << "Unknow functions: "
                  << funcName
                  << std::endl;
        std::exit(1);
    }

    std::vector<Value> args;

    for (ASTNode* child: node->children) {
        args.push_back(eval(child));
    }

    return it->second(args);
}

void Interpreter::printValue(const Value& value) {
    switch (value.type) {
        case ValueType::INT:
            std::cout << value.intValue << std::endl;
            break;

        case ValueType::STRING:
            std::cout << value.stringValue << std::endl;
            break;
    }
}
