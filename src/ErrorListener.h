#pragma once
#include <iostream>
#include "antlr4-runtime.h"

class ErrorListener : public antlr4::BaseErrorListener {
public:
    bool hasErrors = false;
    void syntaxError(antlr4::Recognizer *recognizer, 
                    antlr4::Token *offendingSymbol,
                    size_t line, size_t charPositionInLine,
                    const std::string &msg, std::exception_ptr e) override {
        hasErrors = true;
        std::cerr << "Syntax error at line " << line 
                 << ", position " << charPositionInLine 
                 << ": " << msg << std::endl;
    }
};