module coral:lex.lexer;

import std;
import std.compat;
import :token;


namespace coral::lex {

class Lexer {
private:
  std::string_view source_;
  uint32_t pos_;
  uint32_t length_;
  token::Token eofToken_;

  constexpr auto at(uint32_t posOffset = 0) -> char;
  constexpr void advance();

  void skipWhitespaces();

public:
  explicit constexpr Lexer(std::string_view source, uint32_t pos = -1,
                  uint32_t length = -1)
      : source_(source), pos_(pos >= 0 ? pos : 0),
        length_(length >= 0 ? length : source.size()),
        eofToken_(token::Token(token::kind::Eof, "", length_)) {}

  auto tokenize() -> std::vector<token::Token>;
  auto next() -> token::Token;

  constexpr auto source() -> std::string_view { return source_; };
  constexpr auto pos() -> uint32_t { return pos_; }
  constexpr auto length() -> uint32_t { return length_; }
};

} // namespace coral::lex