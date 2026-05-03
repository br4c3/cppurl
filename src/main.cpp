#include <iostream>
#include <string>

#include "lexer.h"
#include "parser.h"
#include "interpreter.h"

int main() {
    Interpreter interpreter;

    std::string line;

    while (true) {
        std::cout << ">> ";

        if (!std::getline(std::cin, line)) {
            break;  // Ctrl+D
        }

        if (line.empty()) continue;

        line += "\n";

        Lexer lexer(line);
        Parser parser(lexer);

        ASTNode* root = parser.parseProgram();

        interpreter.execute(root);

        deleteAST(root);
    }

    return 0;
}
