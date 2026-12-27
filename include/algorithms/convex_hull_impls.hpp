#ifndef CONVEX_HULL_IMPLS_HPP
#define CONVEX_HULL_IMPLS_HPP

#include "geometry/points.hpp"
#include "util/logger.hpp"

Points jarvisMarchAngle(const Points& points, Logger& logger);
Points jarvisMarchCrossProduct(const Points& points, Logger& logger);

#endif