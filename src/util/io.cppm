module coral:util.io;

import std;

namespace coral::util {

auto readFile(std::filesystem::path filePath) -> std::optional<std::string> {
  if (!std::filesystem::exists(filePath)) {
    return {};
  }

  std::ifstream stream(filePath, std::ios::binary);
  std::string content;

  std::array<char, 4096> buffer;
  std::streamsize readCount;
  do {
    readCount = stream.read(buffer.data(), 4096).gcount();
    content.append(buffer.data(), readCount);
  } while (readCount > 0);

  return content;
}

auto writeFile(std::filesystem::path filePath, std::string content) {
  std::ofstream stream(filePath, std::ios::binary | std::ios::trunc);
  stream << content;
}

} // namespace coral::util