#include "token.h"

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::INTEGER: return "INTEGER";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::PLUS: return "PLUS";
        case TokenType::SUB: return "SUB";
        case TokenType::MULT: return "MULT";
        case TokenType::DIVI: return "DIVI";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::COMMA: return "COMMA";
        case TokenType::NEWLINE: return "NEWLINE";
        case TokenType::PROGRAM: return "PROGRAM";
        case TokenType::END: return "END";
        case TokenType::ERROR: return "ERROR";
    }
    return "UNKNOWN";
}
