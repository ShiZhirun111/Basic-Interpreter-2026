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

  const std::string& text() const noexcept;  // list

 private:
  std::string source_;  // 用于list
};

class RemStatement : public Statement {
 public:
  explicit RemStatement(const std::string& originLine);
  void execute(VarState& state, Program& program) const override;
};

class EndStatement : public Statement {
 public:
  explicit EndStatement(const std::string& originLine);
  void execute(VarState& state, Program& program) const override;
};

class GotoStatement : public Statement {
 public:
  explicit GotoStatement(const std::string& originLine, int line);
  void execute(VarState& state, Program& program) const override;

 private:
  int targetLine;  // goto的行号
};

class PrintStatement : public Statement {
 public:
  explicit PrintStatement(const std::string& originLine,
                          std::unique_ptr<Expression> ptr);
  void execute(VarState& state, Program& program) const override;

 private:
  std::unique_ptr<Expression> ptrExpression;
};

class LetStatement : public Statement {
 public:
  explicit LetStatement(const std::string& originLine,
                        std::unique_ptr<Expression> ptr, std::string name);
  void execute(VarState& state, Program& program) const override;

 private:
  std::unique_ptr<Expression> ptrExpression;
  std::string name;
};

class InputStatement : public Statement {
 public:
  explicit InputStatement(const std::string& originLine, std::string name);
  void execute(VarState& state, Program& program) const override;

 private:
  std::string name;
};

// If：左表达式，右表达式， op， line
class IfStatement : public Statement {
 public:
  explicit IfStatement(const std::string& originLine,
                       std::unique_ptr<Expression> left_ptr,
                       std::unique_ptr<Expression> right_ptr, char op,
                       int line);
  void execute(VarState& state, Program& program) const override;

 private:
  std::unique_ptr<Expression> left_ptr;
  std::unique_ptr<Expression> right_ptr;
  char op;
  int targetLine;
};
// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
