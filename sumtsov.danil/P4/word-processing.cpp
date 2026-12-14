#include "word-processing.hpp"

#include <cstddef>
#include <istream>
#include <ostream>
#include "ascii-string.hpp"
#include "word-input.hpp"
#include "string-operations.hpp"

int sumtsov::processWords(std::istream &in, std::ostream &out)
{
  AsciiString *words = nullptr;
  std::size_t count = 0;

  const bool success = readWords(in, words, count, isSpace);
  if (!success)
  {
    delete[] words;
    return 1;
  }

  try
  {
    const AsciiString exc_second("abc");
    const AsciiString dgt_second("g1h2k");
    for (std::size_t i = 0; i < count; ++i)
    {
      const AsciiString exc = excludeSecond(words[i], exc_second);
      const AsciiString dgt = addDigitsFromSecond(words[i], dgt_second);

      out << exc.cStr() << '\n';
      out << dgt.cStr() << '\n';
    }
  }
  catch (...)
  {
    delete[] words;
    throw;
  }

  delete[] words;
  return 0;
}
