// TODO: Imply interfaces declared in the Recorder.hpp.
#include <Recorder.hpp>
#include <iostream>
void Recorder::add(int line, Statement* stmt) {
  auto it = lines_.find(line);
  if (it != lines_.end() && it->second != stmt) {
    delete it->second;
  }
  lines_[line] = stmt;
}

void Recorder::remove(int line) {
  if (!lines_.count(line)) return;
  auto it = lines_.find(line);
  delete it->second;
  lines_.erase(line);
}

const Statement* Recorder::get(int line) const noexcept {
  auto it = lines_.find(line);
  return (it == lines_.end()) ? nullptr : it->second;
}

bool Recorder::hasLine(int line) const noexcept {
  return lines_.count(line);
}

void Recorder::clear() noexcept {
  for (auto &i : lines_) {
    delete i.second;
  }
  lines_.clear();
}

void Recorder::printLines() const {
  for (auto &i : lines_) {
    std::cout << i.second->text() << std::endl;
  }
}

int Recorder::nextLine(int line) const noexcept {
  auto it = lines_.upper_bound(line);
  if (it == lines_.end()) return -1;
  else return it->first;
}

Recorder::~Recorder() {
  clear();
}