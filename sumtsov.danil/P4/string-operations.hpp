#ifndef STRING_OPERATIONS_HPP
#define STRING_OPERATIONS_HPP

#include "ascii-string.hpp"

namespace sumtsov
{
  AsciiString excludeSecond(const AsciiString &first, const AsciiString &second);
  AsciiString addDigitsFromSecond(const AsciiString &first, const AsciiString &second);
}

#endif
