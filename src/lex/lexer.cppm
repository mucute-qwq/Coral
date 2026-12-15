module coral:lex.lexer;

import std;
import std.compat;
import :token;

namespace coral {
namespace lex {

class Lexer {
private:
  std::string_view source_;
  uint32_t pos_;
  uint32_t length_;
  token::Token eofToken_;

  constexpr char at(uint32_t posOffset = 0);
  constexpr void advance();

  void skipWhitespaces();

public:
  constexpr Lexer(std::string_view source, uint32_t pos = -1,
                  uint32_t length = -1)
      : source_(source), pos_(pos >= 0 ? pos : 0),
        length_(length >= 0 ? length : source.size()),
        eofToken_(token::Token(token::kind::Eof, "", length_)) {}

  std::vector<token::Token> tokenize();
  token::Token next();

  constexpr std::string_view source() { return source_; };
  constexpr uint32_t pos() { return pos_; }
  constexpr uint32_t length() { return length_; }
};

} // namespace lex
} // namespace parserx