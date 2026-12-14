#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace sumtsov
{
  class AsciiString
  {
  public:
    AsciiString();
    explicit AsciiString(const char *text);
    AsciiString(const AsciiString &other);
    AsciiString(AsciiString &&other) noexcept;
    ~AsciiString();

    AsciiString &operator=(const AsciiString &other);
    AsciiString &operator=(AsciiString &&other) noexcept;

    void insert(std::size_t index, char symbol);
    void erase(std::size_t index);
    void pushBack(char symbol);
    void clear() noexcept;

    char &at(std::size_t index);
    const char &at(std::size_t index) const;

    char &operator[](std::size_t index);
    const char &operator[](std::size_t index) const;

    const char *cStr() const noexcept;
    char *data() noexcept;
    const char *data() const noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    char *data_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t capacity);
    void swap(AsciiString &other) noexcept;
  };
}

#endif
