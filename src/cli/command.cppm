module coral:cli.command;

import std;
import :util.io;
import :util.pretty;
import :lex.lexer;
import :parse.parser;

namespace coral::cli {

class Command {
private:
  std::vector<std::string> arguments_;

public:
  explicit constexpr Command(std::vector<std::string> arguments)
      : arguments_(std::move(arguments)) {}

  auto run() -> int {
    std::optional<std::string> sourceContent = util::readFile("../source.co");
    if (!sourceContent.has_value()) {
      std::println("cannot read source file");
      return 1;
    }

    lex::Lexer tokenizer(sourceContent.value());
    std::vector<token::Token> toknes = tokenizer.lex();

    util::writeFile("../lex.txt", util::pretty(toknes));
    std::println("lexed sources");

    parse::Parser parser(toknes);
    // ast::Source source = parser.parse();
    return 0;
  };

  constexpr auto arguments() -> std::span<const std::string> {
    return arguments_;
  };
};
} // namespace coral::cli