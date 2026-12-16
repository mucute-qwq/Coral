module coral;

import std;
import :cli.command;
import :ast.ast_nodes;
import :lex.lexer;
import :parse.parser;
import :util.io;
import :token;

namespace coral::cli {

void parseSource() {
  std::optional<std::string> sourceContent = util::readFile("../source.co");
  if (!sourceContent.has_value()) {
    std::println("cannot read source file");
    return;
  }

  lex::Lexer tokenizer(sourceContent.value());
  std::vector<token::Token> toknes = tokenizer.lex();

  std::string lexContent;
  for (auto token : toknes) {
    lexContent.append(token.to_string()).append("\n");
  }
  lexContent.pop_back();
  util::writeFile("../lex.txt", lexContent);

  parse::Parser parser(toknes);
  // ast::Source source = parser.parse();
}

auto Command::run() -> int {
  parseSource();
  return 0;
}

} // namespace coral::cli