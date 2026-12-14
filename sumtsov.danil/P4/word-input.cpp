#include "word-input.hpp"

#include <cctype>
#include <cstddef>
#include <istream>
#include <utility>
#include "ascii-string.hpp"

bool sumtsov::isSpace(char symbol)
{
  return std::isspace(static_cast< unsigned char >(symbol)) != 0;
}

bool sumtsov::readWords(std::istream &in, AsciiString *&words, std::size_t &count, bool (*is_separator)(char))
{
  words = nullptr;
  count = 0;
  AsciiString current;

  try
  {
    char symbol = '\0';
    while (in.get(symbol))
    {
      if (is_separator(symbol))
      {
        if (!current.empty())
        {
          AsciiString *const updated = new AsciiString[count + 1];
          for (std::size_t i = 0; i < count; ++i)
          {
            updated[i] = std::move(words[i]);
          }
          updated[count] = std::move(current);
          delete[] words;
          words = updated;
          ++count;
        }
      }
      else
      {
        current.pushBack(symbol);
      }
    }

    if (!current.empty())
    {
      AsciiString *const updated = new AsciiString[count + 1];
      for (std::size_t i = 0; i < count; ++i)
      {
        updated[i] = std::move(words[i]);
      }
      updated[count] = std::move(current);
      delete[] words;
      words = updated;
      ++count;
    }
  }
  catch (...)
  {
    delete[] words;
    words = nullptr;
    count = 0;
    throw;
  }

  return in.eof() && count != 0;
}
