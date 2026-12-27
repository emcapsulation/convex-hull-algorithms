#ifndef POINTS_HPP
#define POINTS_HPP

#include "geometry/point.hpp"
#include "util/logger.hpp"

#include <string_view>
#include <vector>

using Points = std::vector<Point>;

Points generatePoints(std::size_t n, double minXY, double maxXY);
std::size_t leftmostLowestPoint(const Points& points);
void outputPoints(const Points& points, std::string_view event, Logger& logger);
void removeDuplicatePoints(Points& points);

#endif