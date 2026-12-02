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
      if (tokens.empty()) {
        continue;
      }
      const Token* it = tokens.peek();
      if (it->type != TokenType::NUMBER) {
        switch (it->type) {
          case TokenType::RUN:
            program.run();
            continue;
          case TokenType::LIST:
            program.list();
            continue;
          case TokenType::CLEAR:
            program.clear();
            continue;
          case TokenType::QUIT:
            return 0;
          case TokenType::HELP:
            //棍木
            continue;
          case TokenType::INDENT:
            program.execute(std::make_unique<IndentStatement>(line).get());
            continue;
          case TokenType::DEDENT:
            program.execute(std::make_unique<DedentStatement>(line).get());
            continue;
          default:
            break;
        }
      }
      ParsedLine parsed = parser.parseLine(tokens, line);
      if (parsed.getLine().has_value()) {
        int line = parsed.getLine().value();
        std::unique_ptr<Statement> stmt = parsed.fetchStatement();
        if (stmt != nullptr) {
          program.addStmt(line, std::move(stmt));
        } else {
          program.removeStmt(line);
        }
      } else {
        std::unique_ptr<Statement> stmt = parsed.fetchStatement();
        if (stmt != nullptr) {
          program.execute(stmt.get());
        }
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}