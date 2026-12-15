module coral;

import std;
import :cli.command;

extern "C++" int main(int argc, const char **argv) {
  std::vector<std::string_view> arguments{};
  for (int index = 0; index < argc; index++) {
    arguments.emplace_back(argv[index]);
  }

  return coral::cli::Command(arguments).run();
}