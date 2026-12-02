#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {
 public:
  explicit Statement(std::string source);
  virtual ~Statement() = default;

  virtual void execute(VarState& state, Program& program) const = 0;

  const std::string& text() const noexcept;

 private:
  std::string source_;
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
class RemStatement : public Statement {
public:
  explicit RemStatement(std::string source);
  void execute(VarState& state, Program& program) const override;
};

class PrintStatement : public Statement {
public:
  explicit PrintStatement(std::string source, Expression* expression);
  void execute(VarState& state, Program& program) const override;
  ~PrintStatement() override;
private:
  Expression* expression_;
};

class LetStatement : public Statement {
public:
  explicit LetStatement(std::string source, Expression* expression, std::string varName);
  void execute(VarState& state, Program& program) const override;
  ~LetStatement() override;
private:
  Expression* expression_;
  std::string varName_;
};

class InputStatement : public Statement {
public:
  explicit InputStatement(std::string source, std::string varName);
  void execute(VarState& state, Program& program) const override;
private:
  std::string varName_;
};

class EndStatement : public Statement {
public:
  explicit EndStatement(std::string source);
  void execute(VarState& state, Program& program) const override;
};

class GotoStatement : public Statement {
public:
  GotoStatement(std::string source, int newLine);
  void execute(VarState&, Program& program) const override;
private:
  int newLine_;
};

class IfStatement : public Statement {
public:
  IfStatement(std::string source, Expression* left, char op,
              Expression* right, int newLine);
  ~IfStatement() override;
  void execute(VarState& state, Program& program) const override;
private:
  Expression* left_;
  Expression* right_;
  char op_;
  int newLine_;
};