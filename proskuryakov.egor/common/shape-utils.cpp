#include "shape-utils.hpp"

#include <algorithm>
#include <ostream>
#include <stdexcept>

namespace proskuryakov
{
  const double half = 0.5;

  void printFrame(std::ostream& out, const rectangle_t& frame)
  {
    out << "width = " << frame.width << ", height = " << frame.height;
    out << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void scaleShape(Shape& shape, const point_t& p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t before = shape.getFrameRect().pos;
    shape.move(p);
    const point_t after = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move((before.x - after.x) * k, (before.y - after.y) * k);
  }

  void scaleAll(Shape* const* shapes, std::size_t size, const point_t& p, double k)
  {
    for (std::size_t i = 0; i < size; ++i)
    {
      scaleShape(*shapes[i], p, k);
    }
  }

  rectangle_t getTotalFrame(const Shape* const* shapes, std::size_t size)
  {
    if (size == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - frame.width * half;
    double right = frame.pos.x + frame.width * half;
    double bottom = frame.pos.y - frame.height * half;
    double top = frame.pos.y + frame.height * half;
    for (std::size_t i = 1; i < size; ++i)
    {
      frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t size)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      out << "Shape " << i + 1 << ": area = " << area << '\n';
      out << "  frame: ";
      printFrame(out, shapes[i]->getFrameRect());
    }
    out << "Total area = " << total_area << '\n';
    out << "Total frame: ";
    printFrame(out, getTotalFrame(shapes, size));
  }
}
