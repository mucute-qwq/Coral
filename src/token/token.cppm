module coral:token;

import std;
import std.compat;
import :token.kind;
import :util.loc;

namespace coral::token {

class Token {
private:
  kind::TokenKind kind_;
  std::string_view content_;
  util::SourceLoc loc_;

public:
  explicit constexpr Token(kind::TokenKind kind, std::string_view content,
                           util::SourceLoc loc)
      : kind_(kind), content_(content), loc_(loc) {};

  constexpr auto kind() -> kind::TokenKind { return kind_; };
  constexpr auto content() -> std::string_view { return content_; }
  constexpr auto loc() -> util::SourceLoc { return loc_; }
  constexpr auto pretty() -> std::string {
    return std::format("{} <- \"{}\" -> [{}, {})", kind_.name, content_,
                       loc_.startPos(), loc_.endPos());
  }
};

} // namespace coral::token