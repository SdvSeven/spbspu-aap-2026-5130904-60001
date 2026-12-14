#include "ascii-string-input.hpp"

#include <istream>
#include "ascii-string.hpp"

bool sumtsov::readLine(std::istream &in, AsciiString &result)
{
  result.clear();

  char symbol = '\0';
  while (in.get(symbol))
  {
    if (symbol == '\n')
    {
      return true;
    }
    result.pushBack(symbol);
  }

  return in.eof() && !result.empty();
}
