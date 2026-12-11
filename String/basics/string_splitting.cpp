// delimiter-based tokenization, implemented using a linear scan.
#include <print>
#include <string>

int main()
{
  std::string text{"apple,banana,orange"};

  /*increments pos by 1 as u_bound would be on the seperator
     so one idx ahead of it is the place to start */
  std::size_t pos{0};
  while (pos < text.length())
  {
    std::size_t u_bound = text.find(',', pos); // finds the new upper bound
    if (u_bound == std::string::npos)
    {
      std::println("{}", text.substr(pos));
      break;
    }
    std::println("{}", text.substr(pos, u_bound - pos)); // u_bound - pos (difference has the actual length of the string to be printed)
    pos = u_bound + 1; // updates the value of pos
  }
  return 0;
}
