module coral:token;

import std;
import std.compat;
import :token.kind;

namespace coral::token {

class Token {
private:
  kind::TokenKind kind_;
  std::string_view content_;
  int32_t pos_;

public:
  constexpr Token(kind::TokenKind kind, std::string_view content = "",
                  int32_t pos = 0)
      : kind_(kind), content_(content), pos_(pos) {};

  constexpr auto kind() -> kind::TokenKind { return kind_; };
  constexpr auto content() -> std::string_view { return content_; }
  constexpr auto pos() -> int32_t { return pos_; }
  constexpr auto length() -> int32_t { return content_.size(); }
};

} // namespace coral::token