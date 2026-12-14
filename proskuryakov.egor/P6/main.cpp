#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/composite-shape.hpp"

namespace proskuryakov
{
  const int err_invalid_data = 1;
  const int err_no_memory = 2;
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

    proskuryakov::CompositeShape shapes;
    shapes.append(proskuryakov::Bubble(bubble_circle_center, bubble_radius, bubble_center));
    shapes.preappend(proskuryakov::Rectangle(rectangle_center, rectangle_width, rectangle_height));
    shapes.add(1, proskuryakov::Diamond(diamond_center, diamond_horizontal, diamond_vertical));

    std::cout << "Before scaling:\n";
    proskuryakov::printShapes(std::cout, shapes.data(), shapes.size());

    proskuryakov::point_t p = {0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter scaling point (x y) and scale factor k: ";
    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Invalid input!\n";
      return proskuryakov::err_invalid_data;
    }

    proskuryakov::scaleAll(shapes.data(), shapes.size(), p, k);

    std::cout << "After scaling:\n";
    proskuryakov::printShapes(std::cout, shapes.data(), shapes.size());
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return proskuryakov::err_invalid_data;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Error: not enough memory\n";
    return proskuryakov::err_no_memory;
  }
  return 0;
}
