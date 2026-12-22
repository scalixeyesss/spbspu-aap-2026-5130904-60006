#include "bubble.hpp"

#include <stdexcept>

namespace proskuryakov
{
  const double pi = 3.14159265358979323846;
  const double radius_to_diameter = 2.0;

  Bubble::Bubble(const point_t& circle_center, double radius, const point_t& center):
    center_(center),
    circle_center_(circle_center),
    radius_(radius)
  {
    if (radius <= 0.0)
    {
      throw std::invalid_argument("Bubble: radius must be positive");
    }
    const double dx = center.x - circle_center.x;
    const double dy = center.y - circle_center.y;
    const double dist_sq = dx * dx + dy * dy;
    if (dist_sq == 0.0)
    {
      throw std::invalid_argument("Bubble: center must not coincide with the circle center");
    }
    if (dist_sq >= radius * radius)
    {
      throw std::invalid_argument("Bubble: center must lie inside the circle");
    }
  }

  Shape* Bubble::clone() const
  {
    return new Bubble(*this);
  }

  double Bubble::getArea() const
  {
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double diameter = radius_ * radius_to_diameter;
    return {diameter, diameter, circle_center_};
  }

  void Bubble::move(const point_t& p)
  {
    move(p.x - center_.x, p.y - center_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
    circle_center_.x += dx;
    circle_center_.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Bubble: scale factor must be positive");
    }
    radius_ *= k;
    circle_center_.x = center_.x + (circle_center_.x - center_.x) * k;
    circle_center_.y = center_.y + (circle_center_.y - center_.y) * k;
  }
}
