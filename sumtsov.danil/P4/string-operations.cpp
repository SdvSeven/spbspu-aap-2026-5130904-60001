#include "string-operations.hpp"

#include <cstddef>
#include "ascii-string.hpp"

namespace sumtsov
{
  bool containsChar(const AsciiString &text, char target)
  {
    for (std::size_t i = 0; i < text.size(); ++i)
    {
      if (text[i] == target)
      {
        return true;
      }
    }
    return false;
  }
}

sumtsov::AsciiString sumtsov::excludeSecond(const AsciiString &first, const AsciiString &second)
{
  AsciiString result;
  for (std::size_t i = 0; i < first.size(); ++i)
  {
    if (!containsChar(second, first[i]))
    {
      result.pushBack(first[i]);
    }
  }
  return result;
}

sumtsov::AsciiString sumtsov::addDigitsFromSecond(const AsciiString &first, const AsciiString &second)
{
  AsciiString result(first);
  for (std::size_t i = 0; i < second.size(); ++i)
  {
    if (second[i] >= '0' && second[i] <= '9')
    {
      result.pushBack(second[i]);
    }
  }
  return result;
}
