#ifndef ASCII_STRING_INPUT_HPP
#define ASCII_STRING_INPUT_HPP

#include <iosfwd>
#include "ascii-string.hpp"

namespace sumtsov
{
  bool readLine(std::istream &in, AsciiString &result);
}

#endif
