#include "geometry/point.hpp"
#include "geometry/points.hpp"
#include "util/logger.hpp"

#include <cstddef>
#include <numbers>


double angleDiff(double theta1, double theta2)
{
	double angleDiff{ theta2 - theta1 };
	return angleDiff < 0 ? angleDiff + (2 * std::numbers::pi) : angleDiff;
}


std::size_t pointWithMinRotation(std::size_t iCur, double prevEdgeAngle, const Points& points, Logger& logger)
{
	double minAngle{ 2 * std::numbers::pi };
	std::size_t iRes{};

	for (std::size_t iCandidate{}; iCandidate < points.size(); ++iCandidate)
	{
		if (iCandidate == iCur)
			continue;

		double horizontalToCandidate{ angleFromHorizontal(points[iCur], points[iCandidate]) };
		double prevEdgeToCandidate{ angleDiff(prevEdgeAngle, horizontalToCandidate) };
		logger.log(kLogConsidering, { points[iCandidate].x, points[iCandidate].y, prevEdgeToCandidate });

		if (prevEdgeToCandidate < minAngle || 
			(prevEdgeToCandidate == minAngle && 
				squaredDistance(points[iCur], points[iCandidate]) > 
				squaredDistance(points[iCur], points[iRes])
			)
		) {
			minAngle = prevEdgeToCandidate;
			iRes = iCandidate;
			logger.log(kLogSelected, { points[iRes].x, points[iRes].y, prevEdgeToCandidate });
		}
	}

	return iRes;
}


Points jarvisMarchAngle(const Points& points, Logger& logger)
{
	if (points.size() <= 1)
		return points;

	Points hull;

	std::size_t iStart{ leftmostLowestPoint(points) };
	std::size_t iCur{ iStart };

	double edgeAngle{ 0.0 };
	do
	{
		hull.emplace_back(points[iCur]);
		logger.log(kLogConfirmed, { points[iCur].x, points[iCur].y, edgeAngle });

		std::size_t iNext{ pointWithMinRotation(iCur, edgeAngle, points, logger) };
		edgeAngle = angleFromHorizontal(points[iCur], points[iNext]);

		iCur = iNext;
	} while (iCur != iStart);

	return hull;
}