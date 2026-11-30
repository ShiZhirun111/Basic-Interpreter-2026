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
// TODO: Imply interfaces declared in the Statement.hpp.
