// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include <iostream>
Recorder::~Recorder() = default;
void Recorder::add(int line, Statement* stmt) {
    lines_[line] = std::unique_ptr<Statement>(stmt);
}

void Recorder::remove(int line) {
    lines_.erase(line);
}

const Statement* Recorder::get(int line) const noexcept{
    auto temp = lines_.find(line);
    if (temp == lines_.end()) {
        return nullptr;
    } else {
        return temp->second.get();
    }
}

bool Recorder::hasLine(int line) const noexcept {
    if (lines_.count(line)) {
        return true;
    } else {
        return false;
    }
}

void Recorder::clear() noexcept {
    lines_.clear();
    return;
}

void Recorder::printLines() const {
    for (auto i = lines_.begin(); i != lines_.end(); ++i) {
        std::cout << i->second->text() << '\n';
    }
}

int Recorder::nextLine(int line) const noexcept {
    auto temp = lines_.upper_bound(line);
    if (temp != lines_.end()) return temp->first;
    else return -1;  // 代表run结束了
}