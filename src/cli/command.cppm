module coral:cli.command;
import std;

namespace coral {
namespace cli {

class Command {
private:
  const std::vector<std::string_view> &arguments_;

public:
  explicit constexpr Command(const std::vector<std::string_view> &arguments)
      : arguments_(arguments) {}

  int run();

  constexpr const std::vector<std::string_view> &arguments() { return arguments_; };
};

} // namespace cli
} // namespace parserx