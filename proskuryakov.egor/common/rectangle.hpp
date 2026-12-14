#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace proskuryakov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t& center, double width, double height);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
