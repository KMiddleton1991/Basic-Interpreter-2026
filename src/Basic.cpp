#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      // TODO: The main function.
      TokenStream tokens = lexer.tokenize(line);
      const Token* firstToken = tokens.peek();
      if (firstToken == nullptr) {
        continue;
      }
      const TokenType type = firstToken->type;
      if (type == TokenType::NUMBER) {
        ParsedLine parsed = parser.parseLine(tokens, line);
        const int lineNumber = *parsed.getLine();
        if (!tokens.empty() || lineNumber <= 0)
          throw BasicError("SYNTAX ERROR");
        if (parsed.getStatement() != nullptr)
          program.addStmt(lineNumber, parsed.fetchStatement());
        else
          program.removeStmt(lineNumber);
        continue;
      }

      if (type == TokenType::LET || type == TokenType::PRINT || type == TokenType::INPUT) {
        ParsedLine parsed = parser.parseLine(tokens, line);
        if (!tokens.empty())
          throw BasicError("SYNTAX ERROR");
        program.execute(parsed.getStatement());
        continue;
      }

      if (tokens.size() != 1)
        throw BasicError("SYNTAX ERROR");

      switch (type) {
        case TokenType::RUN:
          program.run();
          break;
        case TokenType::LIST:
          program.list();
          break;
        case TokenType::CLEAR:
          program.clear();
          break;
        case TokenType::QUIT:
          return 0;
        case TokenType::HELP:
          std::cout
              << "Commands: RUN, LIST, CLEAR, QUIT, HELP\n"
              << "Enter a line number and a statement to save it.\n"
              << "Enter a line number alone to delete that line.\n"
              << "Statements: REM comment, LET var = expr, PRINT expr,\n"
              << "            INPUT var, END, GOTO line,\n"
              << "            IF expr cmp expr THEN line\n"
              << "LET, PRINT and INPUT can run without a line number.\n";
          break;
        default:
          throw BasicError("SYNTAX ERROR");
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}