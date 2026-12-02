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

RemStatement::RemStatement(const std::string& originLine)
    : Statement(originLine) {}
void RemStatement::execute(VarState& state, Program& program) const {}

EndStatement::EndStatement(const std::string& originLine)
    : Statement(originLine) {}
void EndStatement::execute(VarState& state, Program& program) const {
  program.programEnd();
}

GotoStatement::GotoStatement(const std::string& originLine, int line)
    : Statement(originLine), targetLine(line) {}
void GotoStatement::execute(VarState& state, Program& program) const {
  program.changePC(targetLine);
}

PrintStatement::PrintStatement(const std::string& originLine,
                               std::unique_ptr<Expression> ptr)
    : Statement(originLine), ptrExpression(std::move(ptr)) {}
void PrintStatement::execute(VarState& state, Program& program) const {
  std::cout << ptrExpression->evaluate(state) << '\n';
}

LetStatement::LetStatement(const std::string& originLine,
                           std::unique_ptr<Expression> ptr, std::string name)
    : Statement(originLine), ptrExpression(std::move(ptr)), name(name) {}
void LetStatement::execute(VarState& state, Program& program) const {
  int val = ptrExpression->evaluate(state);
  state.setValue(name, val);
}

InputStatement::InputStatement(const std::string& originLine, std::string name)
    : Statement(originLine), name(name) {}
void InputStatement::execute(VarState& state, Program& program) const {
  int val = 0;
  while (true) {
    std::cout << " ? ";
    std::string line;
    if (!std::getline(std::cin, line)) {
      return;
    }
    // 要拦截不是数字的输入
    std::istringstream str(line);  // 把line转化成输入流
    int val = 0;
    char check;
    if (str >> val) {         // 读取是否成功
      if (!(str >> check)) {  // 检查是否有多余的部分
        state.setValue(name, val);
        return;
      }
    }
    // 非法输入
    std::cout << "INVALID NUMBER\n";
  }
}

IfStatement::IfStatement(const std::string& originLine,
                         std::unique_ptr<Expression> left_ptr,
                         std::unique_ptr<Expression> right_ptr, char op,
                         int line)
    : Statement(originLine),
      left_ptr(std::move(left_ptr)),
      right_ptr(std::move(right_ptr)),
      op(op),
      targetLine(line) {}
void IfStatement::execute(VarState& state, Program& program) const {
  int left_val = left_ptr->evaluate(state);
  int right_val = right_ptr->evaluate(state);
  bool result = 0;
  switch (op) {
    case '=': {
      if (left_val == right_val) result = 1;
      break;
    }
    case '<': {
      if (left_val < right_val) result = 1;
      break;
    }
    case '>': {
      if (left_val > right_val) result = 1;
      break;
    }
  }
  if (result) {
    program.changePC(targetLine);
  }
}
// TODO: Imply interfaces declared in the Statement.hpp.
