module coral;

import std;
import :cli.command;
import :lex.lexer;
import :token;

namespace coral::cli {

auto readSource() -> std::string {
  std::filesystem::path sourcePath = "../source.js";
  if (!std::filesystem::exists(sourcePath)) {
    std::println("file {} not found", sourcePath.string());
    return "";
  }

  std::ifstream stream(sourcePath, std::ios::binary);
  std::string content;

  std::array<char, 4096> buffer;
  std::streamsize readCount;
  do {

    readCount = stream.read(buffer.data(), 4096).gcount();
    content.append(buffer.data(), readCount);
  } while (readCount > 0);
  return content;
}

void parseSource() {
  std::string source = readSource();
  lex::Lexer tokenizer(source);
  std::vector<token::Token> toknes = tokenizer.tokenize();

  std::println("{}", source);
}

auto Command::run() -> int {
  parseSource();
  return 0;
}

} // namespace coral::cli