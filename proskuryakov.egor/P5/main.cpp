#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace proskuryakov
{
  const int err_invalid_data = 1;
  const double half = 0.5;

  void scaleShape(Shape& shape, const point_t& p, double k)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(p);
    const point_t after = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move((before.x - after.x) * k, (before.y - after.y) * k);
  }

  void scaleAll(Shape* const* shapes, std::size_t size, const point_t& p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < size; ++i)
    {
      scaleShape(*shapes[i], p, k);
    }
  }

  rectangle_t getTotalFrame(Shape* const* shapes, std::size_t size)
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

  void printFrame(std::ostream& out, const rectangle_t& frame)
  {
    out << "width = " << frame.width << ", height = " << frame.height;
    out << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printShapes(std::ostream& out, const char* const* names, Shape* const* shapes, std::size_t size)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      out << names[i] << ": area = " << area << '\n';
      out << "  frame: ";
      printFrame(out, shapes[i]->getFrameRect());
    }
    out << "Total area = " << total_area << '\n';
    out << "Total frame: ";
    printFrame(out, getTotalFrame(shapes, size));
  }
}

int main()
{
  try
  {
    const proskuryakov::point_t rectangle_center = {0.0, 0.0};
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const proskuryakov::point_t diamond_center = {5.0, 5.0};
    const double diamond_horizontal = 6.0;
    const double diamond_vertical = 4.0;
    const proskuryakov::point_t bubble_circle_center = {-3.0, 2.0};
    const double bubble_radius = 3.0;
    const proskuryakov::point_t bubble_center = {-2.0, 3.0};

    proskuryakov::Rectangle rectangle(rectangle_center, rectangle_width, rectangle_height);
    proskuryakov::Diamond diamond(diamond_center, diamond_horizontal, diamond_vertical);
    proskuryakov::Bubble bubble(bubble_circle_center, bubble_radius, bubble_center);

    const char* names[] = {"Rectangle", "Diamond", "Bubble"};
    proskuryakov::Shape* shapes[] = {&rectangle, &diamond, &bubble};
    const std::size_t size = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    proskuryakov::printShapes(std::cout, names, shapes, size);

    proskuryakov::point_t p = {0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter scaling point (x y) and scale factor k: ";
    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Invalid input!\n";
      return proskuryakov::err_invalid_data;
    }

    proskuryakov::scaleAll(shapes, size, p, k);

    std::cout << "After scaling:\n";
    proskuryakov::printShapes(std::cout, names, shapes, size);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return proskuryakov::err_invalid_data;
  }
  return 0;
}
