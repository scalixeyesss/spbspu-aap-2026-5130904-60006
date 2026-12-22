#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace proskuryakov
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double horizontal_;
    double vertical_;
  };
}

#endif
