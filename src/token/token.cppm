module coral:token;

import std;
import std.compat;
import :token.kind;

namespace coral {
namespace token {

class Token {
private:
  kind::TokenKind kind_;
  std::string_view content_;
  int32_t pos_;

public:
  constexpr Token(kind::TokenKind kind, std::string_view content = "",
                  int32_t pos = 0)
      : kind_(kind), content_(content), pos_(pos) {};

  constexpr kind::TokenKind kind() { return kind_; };
  constexpr std::string_view content() { return content_; }
  constexpr int32_t pos() { return pos_; }
  constexpr int32_t length() { return content_.size(); }
};

} // namespace token
} // namespace parserx