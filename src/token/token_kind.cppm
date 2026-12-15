module coral:token.kind;


namespace coral::token::kind {

struct TokenKind {
  bool isEof = false;
  bool isKeyword = false;
  bool isIdentifier = false;
  bool isLiteral = false;
  bool isOperator = false;
};

constexpr TokenKind Eof{.isEof = true};

} // namespace coral::token::kind