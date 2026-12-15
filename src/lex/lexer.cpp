module coral;
import :lex.lexer;
import :token;
import :util.lex;


namespace coral::lex {

using namespace token;
using namespace util;

constexpr auto Lexer::at(uint32_t posOffset) -> char {
  uint32_t targetPos = pos_ + posOffset;
  return targetPos >= length_ ? '\0' : source_.at(targetPos);
}

constexpr void Lexer::advance() {
  if (pos_ + 1 > length_) {
    return;
  }

  ++pos_;
}

auto Lexer::tokenize() -> std::vector<Token> {
  std::vector<Token> tokens{};

  Token token = next();
  while (!token.kind().isEof) {
    tokens.emplace_back(token);
    token = next();
  }
  return tokens;
}

auto Lexer::next() -> Token {
  if (pos_ < length_) {
    skipWhitespaces();
  }

  return eofToken_;
}

void Lexer::skipWhitespaces() {
  while (isWhitespace(at())) {
    advance();
  }
}

} // namespace coral::lex