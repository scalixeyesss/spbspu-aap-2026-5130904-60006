#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

namespace proskuryakov
{
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    CompositeShape()
  {
    shapes_ = new Shape*[other.size_];
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.shapes_[size_]->clone();
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    CompositeShape()
  {
    swap(other);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    CompositeShape moved(std::move(other));
    swap(moved);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape: invalid insert position");
    }
    Shape** const extended = new Shape*[size_ + 1];
    try
    {
      extended[index] = shape.clone();
    }
    catch (...)
    {
      delete[] extended;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      extended[i] = shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      extended[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = extended;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(empty() ? 0 : size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(empty() ? 0 : size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }
    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(empty() ? 0 : size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  Shape* const* CompositeShape::data() noexcept
  {
    return shapes_;
  }

  const Shape* const* CompositeShape::data() const noexcept
  {
    return shapes_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
