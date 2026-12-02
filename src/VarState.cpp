#include "VarState.hpp"

#include <algorithm>

#include "utils/Error.hpp"

VarState::VarState() {
  scopes.emplace_back();
}

void VarState::setValue(const std::string& name, int value) {
  scopes.back()[name] = value;
}

int VarState::getValue(const std::string& name) const {
  for (auto it = scopes.rbegin(); it != scopes.rend(); it++) {
    if (it->find(name) != it->end()) {
      return it->find(name)->second;
    }
  }
  throw BasicError("VARIABLE NOT DEFINED");
}

void VarState::clear() {
  scopes.clear();
  scopes.emplace_back();
}

void VarState::indent() {
  scopes.emplace_back();
}

void VarState::dedent() {
  if (scopes.size() <= 1) {
    throw BasicError("SCOPE UNDERFLOW");
  }
  scopes.pop_back();
}
