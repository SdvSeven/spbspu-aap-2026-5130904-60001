#ifndef WORD_INPUT_HPP
#define WORD_INPUT_HPP

#include <cstddef>
#include <iosfwd>
#include "ascii-string.hpp"

namespace sumtsov
{
  bool isSpace(char symbol);

  bool readWords(std::istream &in, AsciiString *&words, std::size_t &count, bool (*is_separator)(char));
}

#endif
