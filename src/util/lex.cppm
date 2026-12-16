module coral:util.lex;
import std;
import :token;

namespace coral::util {

constexpr auto isNewLine(const char ch) -> bool {
  return ch == '\r' || ch == '\n';
}

constexpr auto isWhitespace(const char ch) -> bool {
  return isNewLine(ch) || ch == ' ' || ch == '\t' || ch == '\v';
};

constexpr auto isLetter(const char ch) -> bool {
  return ch >= 'a' && ch <= 'z' || ch >= 'A' && ch <= 'Z';
}

constexpr auto isDigit(const char ch) -> bool { return ch >= '0' && ch <= '9'; }

constexpr auto isHexDigit(const char ch) -> bool {
  return isDigit(ch) || ch >= 'a' && ch <= 'f' || ch >= 'A' && ch <= 'F';
}

constexpr auto isKeyword(std::string_view content) -> bool {
  return std::ranges::find(token::kind::Keywords, content) !=
         token::kind::Keywords.end();
}

constexpr auto isOperator(std::string_view content) -> bool {
  return std::ranges::find(token::kind::Operators, content) !=
         token::kind::Operators.end();
}

} // namespace coral::util