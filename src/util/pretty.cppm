module coral:util.pretty;

import std;
import :token;
import :ast.base_nodes;

namespace coral::util {

constexpr auto pretty(std::span<token::Token> tokens) -> std::string {
  std::stringstream stream{};

  for (auto iterator = tokens.begin(); iterator != tokens.end(); iterator++) {
    stream << iterator->pretty();
    if (iterator + 1 < tokens.end()) {
      stream << '\n';
    }
  }

  return stream.str();
}

constexpr auto pretty(ast::AstNode node) -> std::string {
  return "";
}

} // namespace coral::util