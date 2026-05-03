#pragma once

#include <vector>
#include "token.h"

struct ASTNode {
    Token token;
    std::vector<ASTNode*> children;

    ASTNode(Token token);
};

void printAST(ASTNode* node, int depth = 0);

void deleteAST(ASTNode* node);
