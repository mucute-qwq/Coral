module coral:ast.ast_nodes;

import std;
import std.compat;

namespace coral::ast {

class AstNode {
private:
  uint32_t pos_;

protected:
  AstNode(uint32_t pos) : pos_(pos) {};

public:
  constexpr auto pos() -> uint32_t { return pos_; }
};

class Statement : AstNode {
protected:
  Statement(uint32_t pos) : AstNode(pos) {};
};

class Expression : AstNode {
protected:
  Expression(uint32_t pos) : AstNode(pos) {};
};

class Source : AstNode {
private:
  std::vector<Statement> body_;

public:
  Source(uint32_t pos, std::vector<Statement> body)
      : AstNode(pos), body_(std::move(body)) {};
};

} // namespace coral::ast