#include "geometry/points.hpp"
#include "util/logger.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>


Points generatePoints(std::size_t n, double minXY, double maxXY)
{
	static std::mt19937 rng(std::random_device{}());
	std::uniform_real_distribution<double> dist(minXY, maxXY);

	Points v;
	v.reserve(n);

	for (std::size_t i{}; i < n; ++i)
	{
		v.emplace_back(dist(rng), dist(rng));
	}

	return v;
}


std::size_t leftmostLowestPoint(const Points& points)
{
	assert(!points.empty());
	std::size_t iRes{};

	for (std::size_t i{ 1 }; i < points.size(); ++i)
	{
		if (points[i].y < points[iRes].y ||
			(points[i].y == points[iRes].y && points[i].x < points[iRes].x))
		{
			iRes = i;
		}
	}

	return iRes;
}


void outputPoints(const Points& points, std::string_view event, Logger& logger)
{
	for (const auto& point : points)
	{
		logger.log(event, { point.x, point.y, std::nullopt });
	}
}


void removeDuplicatePoints(Points& points)
{
	std::sort(points.begin(), points.end());
	points.erase(std::unique(points.begin(), points.end()), points.end());
}