module coral;
import :lex.lexer;
import :token;
import :util.lex;

namespace coral {
namespace lex {

using namespace token;
using namespace util;

constexpr char Lexer::at(uint32_t posOffset) {
  uint32_t targetPos = pos_ + posOffset;
  return targetPos >= length_ ? '\0' : source_.at(targetPos);
}

constexpr void Lexer::advance() {
  if (pos_ + 1 > length_) {
    return;
  }

  ++pos_;
}

std::vector<Token> Lexer::tokenize() {
  std::vector<Token> tokens{};

  Token token = next();
  while (!token.kind().isEof) {
    tokens.emplace_back(token);
    token = next();
  }
  return tokens;
}

Token Lexer::next() {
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

} // namespace lex
} // namespace parserx