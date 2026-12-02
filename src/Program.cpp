// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include "Statement.hpp"
#include "utils/Error.hpp"
Program::Program() : programCounter_(-1), programEnd_(false) {}

void Program::addStmt(int line, Statement* stmt) {
  recorder_.add(line, stmt);
}

void Program::removeStmt(int line) {
  recorder_.remove(line);
}

void Program::run() {
  programEnd_ = false;
  programCounter_ = recorder_.nextLine(0);
  try {
    while (!programEnd_ && programCounter_ != -1) {
      int currentLine = programCounter_;
      const Statement* stmt = recorder_.get(currentLine);
      programCounter_ = recorder_.nextLine(currentLine);
      stmt->execute(vars_, *this);
    }
  } catch (...) {
    resetAfterRun();
    throw;
  }
  resetAfterRun();
}

void Program::list() const {
  recorder_.printLines();
}

void Program::clear() {
  recorder_.clear();
  vars_.clear();
}

void Program::execute(Statement* stmt) {
  stmt->execute(vars_, *this);
}

int Program::getPC() const noexcept {
  return programCounter_;
}

void Program::programEnd() {
  programEnd_ = true;
}

void Program::changePC(int line) {
  if (!recorder_.hasLine(line)) {
    throw BasicError("LINE NUMBER ERROR");
  }
  programCounter_ = line;
}

void Program::resetAfterRun() noexcept {
  programCounter_ = -1;
  programEnd_ = false;
}