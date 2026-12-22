#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace proskuryakov
{
  class Bubble: public Shape
  {
  public:
    Bubble(const point_t& circle_center, double radius, const point_t& center);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    point_t circle_center_;
    double radius_;
  };
}

#endif
