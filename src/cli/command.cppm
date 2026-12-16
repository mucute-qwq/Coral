module coral:cli.command;
import std;

namespace coral::cli {

class Command {
private:
  std::span<std::string_view> arguments_;

public:
  explicit constexpr Command(std::span<std::string_view> arguments)
      : arguments_(arguments) {}

  auto run() -> int;

  constexpr auto arguments() -> std::span<std::string_view> & { return arguments_; };
};

} // namespace coral::cli