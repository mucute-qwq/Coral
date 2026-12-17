module coral:ast.base_nodes;

import std;
import std.compat;
import :util.loc;

namespace coral::ast {

class AstNode {
private:
  util::SourceLoc pos_;

protected:
  AstNode(util::SourceLoc pos) : pos_(pos) {};

public:
  constexpr auto loc() -> util::SourceLoc { return pos_; }
};

class Expression : AstNode {
protected:
  Expression(util::SourceLoc pos) : AstNode(pos) {};
};

class Statement : AstNode {
protected:
  Statement(util::SourceLoc pos) : AstNode(pos) {};
};

class Source : AstNode {
private:
  std::vector<Statement> body_;

public:
  Source(util::SourceLoc pos, std::vector<Statement> body)
      : AstNode(pos), body_(std::move(body)) {};

  auto body() -> std::vector<Statement> { return body_; }
};

} // namespace coral::ast