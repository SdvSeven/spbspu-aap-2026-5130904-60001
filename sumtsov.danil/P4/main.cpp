#include <cstring>
#include <iostream>
#include <new>
#include "ascii-string.hpp"
#include "ascii-string-input.hpp"
#include "word-processing.hpp"
#include "string-operations.hpp"

int main(int argc, char *argv[])
{
  try
  {
    if (argc != 1)
    {
      if (argc != 2 || std::strcmp(argv[1], "--words") != 0)
      {
        std::cerr << "Error: unknown argument\n";
        return 1;
      }
      if (sumtsov::processWords(std::cin, std::cout) != 0)
      {
        std::cerr << "Error: failed to read input words\n";
        return 1;
      }
      return 0;
    }
    sumtsov::AsciiString first;
    if (!sumtsov::readLine(std::cin, first))
    {
      std::cerr << "Error: failed to read input string\n";
      return 1;
    }

    const sumtsov::AsciiString exc_second("abc");
    const sumtsov::AsciiString dgt_second("g1h2k");

    const sumtsov::AsciiString exc_result = sumtsov::excludeSecond(first, exc_second);
    const sumtsov::AsciiString dgt_result = sumtsov::addDigitsFromSecond(first, dgt_second);

    std::cout << exc_result.cStr() << '\n';
    std::cout << dgt_result.cStr() << '\n';
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: failed to allocate memory\n";
    return 1;
  }
  return 0;
}
