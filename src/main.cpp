#include <fstream>
#include <iostream>
#include <sstream>
#include "antlr4-runtime.h"
#include "AssignmentLexer.h"
#include "AssignmentParser.h"
#include "Interpreter.h"
#include "ErrorListener.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: main <file>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open file " << argv[1] << std::endl;
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    antlr4::ANTLRInputStream inputStream(buffer.str());
    AssignmentLexer lexer(&inputStream);
    antlr4::CommonTokenStream tokens(&lexer);
    AssignmentParser parser(&tokens);

    ErrorListener errorListener;
    lexer.removeErrorListeners();
    parser.removeErrorListeners();
    lexer.addErrorListener(&errorListener);
    parser.addErrorListener(&errorListener);

    AssignmentParser::ProgramContext *tree = parser.program();

    if (errorListener.hasErrors || parser.getNumberOfSyntaxErrors() > 0) {
        return 1;
    }

    try {
        Interpreter interpreter;
        interpreter.visit(tree);
    } catch (const std::exception &e) {
        std::cerr << "Runtime error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}