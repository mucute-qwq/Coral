module coral;

import std;
import :cli.command;

extern "C++" auto main(int argc, const char **argv) -> int {
  std::vector<std::string_view> arguments{};
  for (int index = 0; index < argc; index++) {
    arguments.emplace_back(argv[index]);
  }
  
  return coral::cli::Command(arguments).run();
}