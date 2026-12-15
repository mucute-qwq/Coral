module coral:util.lex;

namespace coral {

namespace util {

constexpr bool isNewLine(const char ch) { return ch == '\r' || ch == '\n'; }

constexpr bool isWhitespace(const char ch) {
  return isNewLine(ch) || ch == ' ' || ch == '\t' || ch == '\v';
};

} // namespace util

} // namespace parserx