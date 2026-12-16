module coral:token.kind;
import std;

namespace coral::token::kind {

class TokenKind {
public:
  std::string_view name;
};

constexpr TokenKind Eof{"eof"};
constexpr TokenKind Identifier{"identifier"};
constexpr TokenKind Literal{"literal"};
constexpr TokenKind Keyword{"keyword"};
constexpr TokenKind Operator{"operator"};

constexpr auto Keywords = std::to_array<std::string_view>({
    "let", "const"
});

constexpr auto Operators = std::to_array<std::string_view>({
  "="
});

} // namespace coral::token::kind