#include "mathutils.h"
#include <cmath>

namespace MathUtils {

int factorial(int n)
{
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

double circleArea(double radius)
{
    return M_PI * radius * radius;
}

} // namespace MathUtils
