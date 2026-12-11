/*De-limiter based string tokenization*/

#include <print>
#include <sstream>
#include <string>

int main() {
  std::string text{"apple,,orange,"};
  std::stringstream ss_obj{text};
  std::string token{}, line{};

  /* ss_obj is the input stream initialized with text.
   * token is the destination buffer where extracted characters are stored temporarily.
   * The delimiter marks the end of the current extraction.
   * The delimiter itself is consumed but not stored in token.
   */
  while (std::getline(ss_obj, token, ',')) {
    line += token + '\n'; // Accumulates each extracted token into line.
  }

  std::print("{}", line);
  return 0;
}
