module coral:lex.lexer;

import std;
import std.compat;
import :token;

namespace coral::lex {

class Lexer {
private:
  std::string_view source_;
  uint32_t pos_ = 0;
  uint32_t prevPos_ = 0;
  std::vector<token::Token> tokens_{};
  bool isPushed_ = false;

  constexpr auto at(uint32_t posOffset = 0) -> char;
  void advance();
  constexpr auto slice() -> std::string_view;
  void pushToken(token::kind::TokenKind kind, bool force = false);
  void skipWhitespace();
  void lexIdentifierOrKeyword();
  void lexLiteral();
  void lexOperator();

public:
  explicit constexpr Lexer(std::string_view source) : source_(source) {}

  auto lex() -> std::vector<token::Token>;

  constexpr auto source() -> std::string_view { return source_; };
  constexpr auto pos() -> uint32_t { return pos_; }
  constexpr auto prevPos() -> uint32_t { return prevPos_; }
};

} // namespace coral::lex