#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.
LetStatement::LetStatement(std::string source, std::string name, Expression* expr)
  : Statement(std::move(source)), name_(std::move(name)), expr_(expr) {}
LetStatement::~LetStatement() {
  delete expr_;
}

void LetStatement::execute(VarState& state, Program&) const {
  state.setValue(name_, expr_->evaluate(state));
}

PrintStatement::PrintStatement(std::string source, Expression* expr)
  : Statement(std::move(source)), expr_(expr) {}
PrintStatement::~PrintStatement() {
  delete expr_;
}

void PrintStatement::execute(VarState& state, Program&) const {
  std::cout << expr_->evaluate(state) << "\n";
}

InputStatement::InputStatement(std::string source, std::string name)
  : Statement(std::move(source)), name_(std::move(name)) {}

void InputStatement::execute(VarState& state, Program&) const {
  while (true) {
    std::string input;
    std::cout << " ? ";
    if (!std::getline(std::cin, input)) {
      throw BasicError("INVALID NUMBER");
    }
    if (!input.empty() && input.back() == '\r') {
      input.pop_back();
    }
    if (input.empty()) {
        std::cout << "INVALID NUMBER\n";
        continue;
    }
    try {
      size_t pos = 0;
      int value = std::stoi(input, &pos);
      if (pos != input.size()) {
        std::cout << "INVALID NUMBER\n";
        continue;
      }
      state.setValue(name_, value);
      break;
    } catch (const std::out_of_range&) {
      std::cout << "INVALID NUMBER\n";
      continue;
    } catch (const std::invalid_argument&) {
      std::cout << "INVALID NUMBER\n";
      continue;
    }
  }
}

GotoStatement::GotoStatement(std::string source, int targetLine)
  : Statement(std::move(source)), targetLine_(targetLine) {}

void GotoStatement::execute(VarState&, Program& program) const {
  program.changePC(targetLine_);
}

IfStatement::IfStatement(std::string source, Expression* left, char op, Expression* right, int targetLine)
  : Statement(std::move(source)), left_(left), right_(right), op_(op), targetLine_(targetLine) {}

IfStatement::~IfStatement() {
  delete left_;
  delete right_;
}

void IfStatement::execute(VarState& state, Program& program) const {
  int lhs = left_->evaluate(state);
  int rhs = right_->evaluate(state);
  bool flag = false;
  switch (op_) {
    case '=':
      flag = (lhs == rhs);
      break;
    case '>':
      flag = (lhs > rhs);
      break;
    case '<':
      flag = (lhs < rhs);
      break;
    default:
      throw BasicError("SYNTAX ERROR");
  }
  if (flag) {
    program.changePC(targetLine_);
  }
}

RemStatement::RemStatement(std::string source) : Statement(std::move(source)) {}

void RemStatement::execute(VarState&, Program&) const {}

EndStatement::EndStatement(std::string source) : Statement(std::move(source)) {}

void EndStatement::execute(VarState&, Program& program) const {
  program.programEnd();
}
