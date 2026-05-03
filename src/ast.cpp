#include <iostream>
#include "ast.h"

ASTNode::ASTNode(Token token)
    : token(token) {}

void printAST(ASTNode* node, int depth) {
    if (node == nullptr) return;

    for (int i = 0; i < depth; i++) {
        std::cout << "  ";
    }

    std::cout << tokenTypeToString(node->token.type)
              << " : "
              << node->token.value
              << std::endl;

    for (ASTNode* child : node->children) {
        printAST(child, depth + 1);
    }
}

void deleteAST(ASTNode* node) {
    if (node == nullptr) return;

    for (ASTNode* child : node->children) {
        deleteAST(child);
    }

    delete node;
}
