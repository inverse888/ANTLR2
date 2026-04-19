#pragma once
#include <any>
#include <string>
#include <map>
#include <iostream>
#include <stdexcept>
#include "AssignmentBaseVisitor.h"

class Interpreter : public AssignmentBaseVisitor {
public:
    std::map<std::string, int> variables;

    std::any visitProgram(AssignmentParser::ProgramContext *ctx) override {
        for (auto stmt : ctx->statement()) {
            visit(stmt);
        }
        // Выводим итоговые значения переменных в алфавитном порядке
        for (const auto& [name, val] : variables) {
            std::cout << name << " = " << val << std::endl;
        }
        return 0;
    }

    std::any visitStatement(AssignmentParser::StatementContext *ctx) override {
        std::string varName = ctx->ID()->getText();
        int value = std::any_cast<int>(visit(ctx->expr()));
        variables[varName] = value;
        return value;
    }

    std::any visitExpr(AssignmentParser::ExprContext *ctx) override {
        int result = std::any_cast<int>(visit(ctx->term(0)));
        for (size_t i = 1; i < ctx->term().size(); ++i) {
            result += std::any_cast<int>(visit(ctx->term(i)));
        }
        return result;
    }

    std::any visitTerm(AssignmentParser::TermContext *ctx) override {
        int result = std::any_cast<int>(visit(ctx->factor(0)));
        for (size_t i = 1; i < ctx->factor().size(); ++i) {
            std::string op = ctx->children[i * 2 - 1]->getText();
            int right = std::any_cast<int>(visit(ctx->factor(i)));
            
            if (op == "*") result *= right;
            else if (op == "/") {
                if (right == 0) throw std::runtime_error("Division by zero");
                result /= right;
            }
            else if (op == "%") {
                if (right == 0) throw std::runtime_error("Modulo by zero");
                result %= right;
            }
        }
        return result;
    }

    std::any visitFactor(AssignmentParser::FactorContext *ctx) override {
        if (ctx->INT()) {
            return std::stoi(ctx->INT()->getText());
        } else if (ctx->ID()) {
            std::string name = ctx->ID()->getText();
            if (variables.find(name) == variables.end()) {
                throw std::runtime_error("Undefined variable: " + name);
            }
            return variables[name];
        } else if (ctx->expr()) {
            return visit(ctx->expr());
        }
        throw std::runtime_error("Invalid factor");
    }
};