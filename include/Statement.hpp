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
// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
