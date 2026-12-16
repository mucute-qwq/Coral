module;
#include <cassert>
module coral;

import std;
import :parse.parser;

namespace coral::parse {

using namespace ast;

constexpr auto Parser::at(uint32_t tokenPosOffset) -> token::Token {
  uint32_t targetTokenPos = tokenPos_ + tokenPosOffset;
  return targetTokenPos >= tokens_.size() ? tokens_.at(tokens_.size() - 1)
                                          : tokens_.at(targetTokenPos);
}

void Parser::advance() {
  if (tokenPos_ >= tokens_.size()) {
    return;
  }

  ++tokenPos_;
}

auto Parser::parse() -> Source {
  uint32_t pos = at().pos();
  std::vector<Statement> body{};
  while (tokenPos_ < tokens_.size()) {
    body.emplace_back(parseStatement());
  }
  return Source{pos, body};
}

auto Parser::parseStatement() -> Statement {
  throw 1;
}

} // namespace coral::parse