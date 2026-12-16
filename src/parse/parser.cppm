module coral:parse.parser;

import :ast.ast_nodes;
import std;
import :token;

namespace coral::parse {

class Parser {
private:
  std::span<token::Token> tokens_;
  uint32_t tokenPos_ = 0;

  constexpr auto at(uint32_t tokenPosOffset = 0) -> token::Token;
  void advance();

public:
  explicit constexpr Parser(std::span<token::Token> tokens)
      : tokens_(tokens) {};

  auto parse() -> ast::Source;
  auto parseStatement() -> ast::Statement;

  constexpr auto tokens() -> std::span<token::Token> { return tokens_; };
  constexpr auto tokenPos() -> uint32_t { return tokenPos_; };
};

} // namespace coral::parse