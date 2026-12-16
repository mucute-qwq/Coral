module coral;
import :lex.lexer;
import :token;
import :util.lex;

namespace coral::lex {

using namespace token;
using namespace token::kind;
using namespace util;

constexpr auto Lexer::at(uint32_t posOffset) -> char {
  uint32_t targetPos = pos_ + posOffset;
  return targetPos >= source_.size() ? '\0' : source_.at(targetPos);
}

void Lexer::advance() {
  if (pos_ > source_.size()) {
    return;
  }

  ++pos_;
}

constexpr auto Lexer::slice() -> std::string_view {
  return source_.subview(prevPos_, pos_ - prevPos_);
}

void Lexer::pushToken(TokenKind kind, bool force) {
  if (prevPos_ == pos_ && !force) {
    return;
  }

  Token token{kind, slice(), prevPos_};
  tokens_.emplace_back(token);
  isPushed_ = true;
  prevPos_ = pos_;
}

auto Lexer::lex() -> std::vector<Token> {
  while (pos_ <= source_.size()) {
    isPushed_ = false;

    skipWhitespace();
    lexOperator();
    lexLiteral();
    lexIdentifierOrKeyword();

    if (!isPushed_) {
      advance();
    }
  }

  pushToken(Eof);
  return std::move(tokens_);
}

void Lexer::skipWhitespace() {
  while (isWhitespace(at())) {
    advance();
  }
  prevPos_ = pos_;
}

void Lexer::lexIdentifierOrKeyword() {
  if (isPushed_ || !isLetter(at())) {
    return;
  }

  while (isLetter(at()) || isDigit(at())) {
    advance();
  }

  std::string_view content = slice();
  if (isKeyword(content)) {
    pushToken(Keyword);
    return;
  }

  pushToken(Identifier);
}

void Lexer::lexLiteral() {
  if (isPushed_ || !isDigit(at())) {
    return;
  }

  if (at() == '0' && at(1) == 'x' && isHexDigit(at(2))) {
    pos_ += 3;
    while (isHexDigit(at())) {
      advance();
    }

    pushToken(Literal);
    return;
  }

  while (isDigit(at())) {
    advance();
  }

  pushToken(Literal);
}

void Lexer::lexOperator() {
  if (isPushed_ || !isOperator(source_.subview(pos_, 1))) {
    return;
  }

  // Longest match principle
  std::string content;
  while (isOperator(content += at())) {
    advance();
  };

  pushToken(Operator);
}

} // namespace coral::lex