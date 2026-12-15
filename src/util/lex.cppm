module coral:util.lex;

namespace coral::util {

constexpr auto isNewLine(const char ch) -> bool { return ch == '\r' || ch == '\n'; }

constexpr auto isWhitespace(const char ch) -> bool {
  return isNewLine(ch) || ch == ' ' || ch == '\t' || ch == '\v';
};

} // namespace coral::util