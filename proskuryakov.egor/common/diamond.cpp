#include "diamond.hpp"

#include <stdexcept>

namespace proskuryakov
{
  const double half = 0.5;

  Diamond::Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal):
    center_(center),
    horizontal_(horizontal_diagonal),
    vertical_(vertical_diagonal)
  {
    if (horizontal_diagonal <= 0.0 || vertical_diagonal <= 0.0)
    {
      throw std::invalid_argument("Diamond: diagonals must be positive");
    }
  }

  Shape* Diamond::clone() const
  {
    return new Diamond(*this);
  }

  double Diamond::getArea() const
  {
    return horizontal_ * vertical_ * half;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {horizontal_, vertical_, center_};
  }

  void Diamond::move(const point_t& p)
  {
    center_ = p;
  }

  void Diamond::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Diamond: scale factor must be positive");
    }
    horizontal_ *= k;
    vertical_ *= k;
  }
}
