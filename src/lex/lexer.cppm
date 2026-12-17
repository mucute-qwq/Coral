module coral:lex.lexer;

import std;
import std.compat;
import :util.loc;
import :util.lex;
import :token;

namespace coral::lex {

class Lexer {
private:
  std::string_view source_;
  uint32_t pos_ = 0;
  uint32_t prevPos_ = 0;
  std::vector<token::Token> tokens_{};
  bool isPushed_ = false;

  auto at(uint32_t posOffset = 0) -> char {
    uint32_t targetPos = pos_ + posOffset;
    return targetPos >= source_.size() ? '\0' : source_.at(targetPos);
  };

  void advance() {
    if (pos_ > source_.size()) {
      return;
    }

    ++pos_;
  };

  auto slice() -> std::string_view {
    return source_.subview(prevPos_, pos_ - prevPos_);
  };

  void pushToken(token::kind::TokenKind kind, bool force = false) {
    if (prevPos_ == pos_ && !force) {
      return;
    }

    token::Token token(kind, slice(),
                       util::SourceLoc(prevPos_, prevPos_ - pos_));
    tokens_.emplace_back(token);
    isPushed_ = true;
    prevPos_ = pos_;
  };

  void skipWhitespace() {
    while (util::isWhitespace(at())) {
      advance();
    }
    prevPos_ = pos_;
  };

  void lexIdentifierOrKeyword() {
    if (isPushed_ || !util::isLetter(at())) {
      return;
    }

    while (util::isLetter(at()) || util::isDigit(at())) {
      advance();
    }

    std::string_view content = slice();
    if (util::isKeyword(content)) {
      pushToken(token::kind::Keyword);
      return;
    }

    pushToken(token::kind::Identifier);
  };

  void lexLiteral() {
    if (isPushed_ || !util::isDigit(at())) {
      return;
    }

    if (at() == '0' && at(1) == 'x' && util::isHexDigit(at(2))) {
      pos_ += 3;
      while (util::isHexDigit(at())) {
        advance();
      }

      pushToken(token::kind::Literal);
      return;
    }

    while (util::isDigit(at())) {
      advance();
    }

    pushToken(token::kind::Literal);
  };

  void lexOperator() {
    if (isPushed_ || !util::isOperator(source_.subview(pos_, 1))) {
      return;
    }

    // Longest match principle
    std::string content;
    while (util::isOperator(content += at())) {
      advance();
    };

    pushToken(token::kind::Operator);
  };

public:
  explicit Lexer(std::string_view source) : source_(source) {}

  auto lex() -> std::vector<token::Token> {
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

    pushToken(token::kind::Eof);
    return std::move(tokens_);
  };

  auto source() -> std::string_view { return source_; };
  auto pos() const -> uint32_t { return pos_; }
  auto prevPos() const -> uint32_t { return prevPos_; }
};

} // namespace coral::lex