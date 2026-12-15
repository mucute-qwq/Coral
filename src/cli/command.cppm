module coral:cli.command;
import std;

namespace coral::cli {

class Command {
private:
  const std::vector<std::string_view> &arguments_;

public:
  explicit constexpr Command(const std::vector<std::string_view> &arguments)
      : arguments_(arguments) {}

  auto run() -> int;

  constexpr auto arguments() -> const std::vector<std::string_view> & { return arguments_; };
};

} // namespace coral::cli