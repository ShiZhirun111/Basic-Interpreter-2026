// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"

#include <iostream>

#include "utils/Error.hpp"
Program::Program() {}

void Program::addStmt(int line, Statement* stmt) {
  recorder_.add(line, stmt);  // 裸指针被Record.add转化为智能指针
}

void Program::removeStmt(int line) { recorder_.remove(line); }

void Program::run() {
  programEnd_ = false;
  pcChanged_ = false;
  programCounter_ = recorder_.nextLine(0);
  while (!programEnd_ && programCounter_ != -1) {
    pcChanged_ = false;
    auto stmt = recorder_.get(programCounter_);
    try {
      execute(stmt);
    } catch(const BasicError &error) {
        std::cout << error.message() << '\n';
        programEnd_ = true;
    }

    if (!pcChanged_) {
      programCounter_ = recorder_.nextLine(programCounter_);
    }
  }
  resetAfterRun();
}

void Program::list() const { recorder_.printLines(); }

void Program::clear() {
  recorder_.clear();
  vars_.clear();
}

void Program::execute(const Statement* stmt) { stmt->execute(vars_, *this); }

int Program::getPC() const noexcept { return programCounter_; }

void Program::changePC(int line) {
  if (recorder_.hasLine(line)) {
    programCounter_ = line;
    pcChanged_ = true;
  } else {
    throw BasicError("LINE NUMBER ERROR");
  }
}

void Program::programEnd() { programEnd_ = true; }

void Program::resetAfterRun() noexcept {
  programCounter_ = 0;
  programEnd_ = false;
  pcChanged_ = false;
}