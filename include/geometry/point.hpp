#ifndef POINT_HPP
#define POINT_HPP

struct Point {
	double x{};
	double y{};

	auto operator<=>(const Point&) const = default;

	Point operator-(const Point& other) const
	{
		return { .x = x - other.x, .y = y - other.y };
	}
};

double angleFromHorizontal(const Point& tail, const Point& tip);
double crossProduct2d(const Point& origin, const Point& a, const Point& b);
double squaredDistance(const Point& a, const Point& b);

#endif