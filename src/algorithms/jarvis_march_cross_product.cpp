#include "geometry/point.hpp"
#include "geometry/points.hpp"
#include "util/logger.hpp"

#include <cstddef>


std::size_t pointWithMinRotation(std::size_t iCur, const Points& points, Logger& logger)
{
	std::size_t iRes{ (iCur + 1) % points.size() };
	logger.log(kLogSelected, { points[iRes].x, points[iRes].y, std::nullopt });

	for (std::size_t iCandidate{}; iCandidate < points.size(); ++iCandidate)
	{
		if (iCandidate == iCur || iCandidate == iRes)
			continue;

		double crossProduct{ crossProduct2d(points[iCur], points[iRes], points[iCandidate]) };
		logger.log(kLogConsidering, { points[iCandidate].x, points[iCandidate].y, crossProduct });

		if (crossProduct < 0 ||
			(crossProduct == 0 &&
				squaredDistance(points[iCur], points[iCandidate]) >
				squaredDistance(points[iCur], points[iRes])
			)
		) {
			iRes = iCandidate;
			logger.log(kLogSelected, { points[iRes].x, points[iRes].y, crossProduct });
		}
	}

	return iRes;
}


Points jarvisMarchCrossProduct(const Points& points, Logger& logger)
{
	if (points.size() <= 1)
		return points;

	Points hull;

	std::size_t iStart{ leftmostLowestPoint(points) };
	std::size_t iCur{ iStart };

	do
	{
		hull.emplace_back(points[iCur]);
		logger.log(kLogConfirmed, { points[iCur].x, points[iCur].y, std::nullopt });

		iCur = pointWithMinRotation(iCur, points, logger);
	} while (iCur != iStart);

	return hull;
}