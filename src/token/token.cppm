module coral:token;

import std;
import std.compat;
import :token.kind;

namespace coral::token {

class Token {
private:
  kind::TokenKind kind_;
  std::string_view content_;
  uint32_t pos_;

public:
  explicit constexpr Token(kind::TokenKind kind, std::string_view content = "",
                           uint32_t pos = 0)
      : kind_(kind), content_(content), pos_(pos) {};

  constexpr auto kind() -> kind::TokenKind { return kind_; };
  constexpr auto content() -> std::string_view { return content_; }
  constexpr auto pos() -> uint32_t { return pos_; }
  constexpr auto length() -> uint32_t { return content_.size(); }
  constexpr auto to_string() -> std::string {
    return std::format("{} <- \"{}\" -> [{}, {})", kind_.name, content_, pos_,
                       pos_ + length());
  }
};

} // namespace coral::token