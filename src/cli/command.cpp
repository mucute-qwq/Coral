module coral;

import std;
import :cli.command;
import :lex.lexer;
import :token;

namespace coral {
namespace cli {

std::string readSource() {
  std::filesystem::path sourcePath = "../source.js";
  if (!std::filesystem::exists(sourcePath)) {
    std::println("file {} not found", sourcePath.string());
    return "";
  }

  std::ifstream stream(sourcePath, std::ios::binary);
  std::string content;

  char buffer[4096];
  std::streamsize readCount;
  do {
    readCount = stream.read(buffer, 4096).gcount();
    content.append(buffer, readCount);
  } while (readCount > 0);
  return content;
}

void parseSource() {
  std::string source = readSource();
  lex::Lexer tokenizer(source);
  std::vector<token::Token> toknes = tokenizer.tokenize();

  std::println("{}", source);
}

int Command::run() {
  parseSource();
  return 0;
}

} // namespace cli
} // namespace parserx