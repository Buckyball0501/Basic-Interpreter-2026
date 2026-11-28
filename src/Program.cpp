// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include "Statement.hpp"
#include "utils/Error.hpp"

#include <iostream>

Program::Program() : programCounter_(0), programEnd_(false) {}

Program::void addStmt(int line, Statement* stmt) {
  recorder_.add(line, stmt);
}
Program::void removeStmt(int line) {
  recorder_.remove(line);
}

Program::void run() {
  resetAfterRun();
  int line = recorder_.nextLine(0);
  programCounter_ = line;
  while (line != -1 && !programEnd_) {
    const Statement* stmt = recorder_.get(line);
    if (stmt == nullptr) {
      throw BasicError("LINE NUMBER ERROR");
    }
    programCounter_ = line;
    stmt->execute(vars_, *this);
    if (programEnd_) {
      break;
    }
    if (programCounter_ == line) {
      line = recorder_.nextLine(line);
    } else {
      line = programCounter_;
    }
  }
  resetAfterRun();
}
Program::void list() const {
  recorder_.printLines();
}
Program::void clear() {
  recorder_.clear();
  vars_.clear();
  resetAfterRun();
}

Program::void execute(Statement* stmt) {
  stmt->execute(vars_, *this);
}

Program::int getPC() const noexcept {
  return programCounter_;
}
Program::void changePC(int line) {
  programCounter_ = line;
}
Program::void programEnd() {
  programEnd_ = true;
}

Program::void resetAfterRun() noexcept {
  programCounter_ = 0;
  programEnd_ = false;
}