#include "geometry/point.hpp"

#include <cassert>
#include <cmath>
#include <numbers>


double angleFromHorizontal(const Point& tail, const Point& tip)
{
	double yDiff{ tip.y - tail.y };
	double xDiff{ tip.x - tail.x };

	assert(!(yDiff == 0.0 && xDiff == 0.0));

	double aTan{ std::atan2(yDiff, xDiff) };
	if (aTan < 0)
		aTan += (2 * std::numbers::pi);
	return aTan;
}


double crossProduct2d(const Point& origin, const Point& a, const Point& b)
{
	Point u{ a - origin }, v{ b - origin };
	return (u.x * v.y) - (u.y * v.x);
}


double squaredDistance(const Point& a, const Point& b)
{
	double xDiff{ a.x - b.x };
	double yDiff{ a.y - b.y };

	return xDiff * xDiff + yDiff * yDiff;
}