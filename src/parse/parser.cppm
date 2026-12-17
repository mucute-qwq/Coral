module coral:parse.parser;

import :ast.base_nodes;
import std;
import :token;

namespace coral::parse {

class Parser {
private:
  std::span<token::Token> tokens_;
  uint32_t tokenPos_ = 0;

  auto at(uint32_t tokenPosOffset = 0) -> token::Token {
    uint32_t targetTokenPos = tokenPos_ + tokenPosOffset;
    return targetTokenPos >= tokens_.size() ? tokens_.at(tokens_.size() - 1)
                                            : tokens_.at(targetTokenPos);
  };
  void advance() {
    if (tokenPos_ >= tokens_.size()) {
      return;
    }

    ++tokenPos_;
  };

public:
  explicit Parser(std::span<token::Token> tokens) : tokens_(tokens) {};

  auto parse() -> ast::Source {
    // uint32_t pos = at().loc().startPos();
    // std::vector<ast::Statement> body{};
    // while (tokenPos_ < tokens_.size()) {
    //   body.emplace_back(parseStatement());
    // }
    // return ast::Source{pos, body};
    throw 2;
  };

  auto parseStatement() -> ast::Statement { throw 1; };

  auto tokens() -> std::span<token::Token> { return tokens_; };
  auto tokenPos() const -> uint32_t { return tokenPos_; };
};

} // namespace coral::parse