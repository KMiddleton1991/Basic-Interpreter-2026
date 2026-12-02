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
// RemStatement
RemStatement::RemStatement(std::string source) : Statement(std::move(source)) {}

void RemStatement::execute(VarState& state, Program& program) const {}

// PrintStatement
PrintStatement::PrintStatement(std::string source, Expression* expression)
  : Statement(std::move(source)), expression_(expression) {}

PrintStatement::~PrintStatement() {
  delete expression_;
}

void PrintStatement::execute(VarState& state, Program& program) const {
  std::cout << expression_->evaluate(state) << std::endl;
}

// LetStatement
LetStatement::LetStatement(std::string source, Expression* expression, std::string varName)
  : Statement(std::move(source)), expression_(expression), varName_(std::move(varName)){}

LetStatement::~LetStatement() {
  delete expression_;
}

void LetStatement::execute(VarState& state, Program& program) const {
  state.setValue(varName_, expression_->evaluate(state));
}

// InputStatement
InputStatement::InputStatement(std::string source, std::string varName)
  : Statement(std::move(source)), varName_(std::move(varName)){}

void InputStatement::execute(VarState& state, Program& program) const {
  while (true) {
    std::cout << " ? ";
    std::string input;
    if (!std::getline(std::cin, input)) return;
    std::istringstream in(input);
    int value;
    char rest;
    if ((in >> value) && (!(in >> rest))) {
      state.setValue(varName_, value);
      return;
    } else {
      std::cout << "INVALID NUMBER" << std::endl;
    }
  }
}

// EndStatement
EndStatement::EndStatement(std::string source) : Statement(std::move(source)) {}

void EndStatement::execute(VarState& state, Program& program) const {
  program.programEnd();
}

// GotoStatement
GotoStatement::GotoStatement(std::string source, int newLine)
    : Statement(std::move(source)), newLine_(newLine) {}

void GotoStatement::execute(VarState&, Program& program) const {
  program.changePC(newLine_);
}

// IfStatement
IfStatement::IfStatement(std::string source, Expression* left, char op, Expression* right, int newLine)
  : Statement(std::move(source)), left_(left), right_(right), op_(op), newLine_(newLine) {}

IfStatement::~IfStatement() {
  delete left_;
  delete right_;
}

void IfStatement::execute(VarState& state, Program& program) const {
  int left = left_->evaluate(state);
  int right = right_->evaluate(state);
  if ((op_ == '<' && left < right) || (op_ == '>' && left > right) || (op_ == '=' && left == right)) {
    program.changePC(newLine_);
  }
}