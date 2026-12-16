module coral:token.kind;
import std;
import std.compat;

namespace coral::token::kind {

class TokenKind {
public:
  std::string_view name;
};

class OperatorDescriptor {
public:
  uint32_t priority;
  bool isAssign;
  bool isBinary;
  bool isUnary;
  bool isUpdate;
  bool isRightAssociative;
};

constexpr TokenKind Eof{"eof"};
constexpr TokenKind Identifier{"identifier"};
constexpr TokenKind Literal{"literal"};
constexpr TokenKind Keyword{"keyword"};
constexpr TokenKind Operator{"operator"};

const auto Keywords = std::unordered_set<std::string_view>{
    // Variable or constant declaration keywords
    "let",
    "val",

    // Basic type keywords
    "i8",
    "i16",
    "i32",
    "i64",
    "u8",
    "u16",
    "u32",
    "u64",

    // Function keywords
    "func",
    "return",
};

const auto Operators =
    std::unordered_map<std::string_view, const OperatorDescriptor>{
        // Assignment operators
        {"=", OperatorDescriptor{.priority = 2, .isAssign = true}},
        {"+=", OperatorDescriptor{.priority = 2, .isAssign = true}},
        {"-=", OperatorDescriptor{.priority = 2, .isAssign = true}},
        {"*=", OperatorDescriptor{.priority = 2, .isAssign = true}},
        {"/=", OperatorDescriptor{.priority = 2, .isAssign = true}},

        // Binary operators
        {"+", OperatorDescriptor{.priority = 12, .isBinary = true}},
        {"-", OperatorDescriptor{.priority = 12, .isBinary = true}},
        {"*", OperatorDescriptor{.priority = 13, .isBinary = true}},
        {"/", OperatorDescriptor{.priority = 13, .isBinary = true}},
        {"**", OperatorDescriptor{.priority = 14,
                                  .isBinary = true,
                                  .isRightAssociative = true}},

        // Type declaration operators
        {":", OperatorDescriptor{}},

        // Function operators
        {"->", OperatorDescriptor{}},
        {"{", OperatorDescriptor{}},
        {"}", OperatorDescriptor{}},
};

} // namespace coral::token::kind