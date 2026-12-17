module coral:util.loc;
import std.compat;

namespace coral::util {

class SourceLoc {
private:
  uint32_t startPos_;
  uint32_t length_;

public:
  SourceLoc(uint32_t startPos, uint32_t length)
      : startPos_(startPos), length_(length) {};

  auto startPos() const -> uint32_t { return startPos_; }
  auto endPos() const -> uint32_t { return startPos_ + length_; }
  auto length() const -> uint32_t { return length_; }
};

} // namespace coral::util