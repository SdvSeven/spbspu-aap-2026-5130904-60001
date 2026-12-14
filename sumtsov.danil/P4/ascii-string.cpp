#include "ascii-string.hpp"

#include <cstddef>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <utility>

sumtsov::AsciiString::AsciiString():
  data_(new char[1]{'\0'}),
  size_(0),
  capacity_(0)
{}

sumtsov::AsciiString::AsciiString(const char *text):
  data_(nullptr),
  size_(0),
  capacity_(0)
{
  if (text == nullptr)
  {
    throw std::invalid_argument("null string");
  }
  const std::size_t length = std::strlen(text);
  data_ = new char[length + 1];
  std::memcpy(data_, text, length + 1);
  size_ = length;
  capacity_ = length;
}

sumtsov::AsciiString::AsciiString(const AsciiString &other):
  AsciiString(other.cStr())
{}

sumtsov::AsciiString::AsciiString(AsciiString &&other) noexcept:
  data_(other.data_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

sumtsov::AsciiString::~AsciiString()
{
  delete[] data_;
}

sumtsov::AsciiString &sumtsov::AsciiString::operator=(const AsciiString &other)
{
  if (this != &other)
  {
    AsciiString copy(other);
    swap(copy);
  }
  return *this;
}

sumtsov::AsciiString &sumtsov::AsciiString::operator=(AsciiString &&other) noexcept
{
  if (this != &other)
  {
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

void sumtsov::AsciiString::reserve(std::size_t capacity)
{
  if (capacity <= capacity_)
  {
    return;
  }
  if (capacity == std::numeric_limits< std::size_t >::max())
  {
    throw std::length_error("string too large");
  }
  char *const updated = new char[capacity + 1];
  if (data_ != nullptr)
  {
    std::memcpy(updated, data_, size_ + 1);
  }
  else
  {
    updated[0] = '\0';
  }
  delete[] data_;
  data_ = updated;
  capacity_ = capacity;
}

void sumtsov::AsciiString::insert(std::size_t index, char symbol)
{
  if (index > size_)
  {
    throw std::out_of_range("invalid insertion index");
  }
  if (symbol == '\0')
  {
    throw std::invalid_argument("null character");
  }
  if (size_ == capacity_)
  {
    const std::size_t maximum = std::numeric_limits< std::size_t >::max() - 1;
    if (size_ == maximum)
    {
      throw std::length_error("string too large");
    }
    const std::size_t next = capacity_ > maximum / 2 ? maximum : capacity_ * 2;
    reserve(next > size_ ? next : 1);
  }
  std::memmove(data_ + index + 1, data_ + index, size_ - index + 1);
  data_[index] = symbol;
  ++size_;
}

void sumtsov::AsciiString::erase(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("invalid removal index");
  }
  std::memmove(data_ + index, data_ + index + 1, size_ - index);
  --size_;
}

void sumtsov::AsciiString::pushBack(char symbol)
{
  insert(size_, symbol);
}

void sumtsov::AsciiString::clear() noexcept
{
  size_ = 0;
  if (data_ != nullptr)
  {
    data_[0] = '\0';
  }
}

char &sumtsov::AsciiString::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("invalid character index");
  }
  return data_[index];
}

const char &sumtsov::AsciiString::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("invalid character index");
  }
  return data_[index];
}

char &sumtsov::AsciiString::operator[](std::size_t index)
{
  return data_[index];
}

const char &sumtsov::AsciiString::operator[](std::size_t index) const
{
  return data_[index];
}

const char *sumtsov::AsciiString::cStr() const noexcept
{
  return data_ == nullptr ? "" : data_;
}

char *sumtsov::AsciiString::data() noexcept
{
  return data_;
}

const char *sumtsov::AsciiString::data() const noexcept
{
  return cStr();
}

std::size_t sumtsov::AsciiString::size() const noexcept
{
  return size_;
}

bool sumtsov::AsciiString::empty() const noexcept
{
  return size_ == 0;
}

void sumtsov::AsciiString::swap(AsciiString &other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}
