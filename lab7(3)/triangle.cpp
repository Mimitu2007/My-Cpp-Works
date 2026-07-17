#include "triangle.h"
#include <math.h>

Result calculate_triangle(double a) {
    Result res;
    res.p = 3 * a;
    res.s = (sqrt(3) / 4) * pow(a, 2);
    return res;
}