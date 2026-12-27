#include "algorithms/convex_hull_impls.hpp"
#include "geometry/points.hpp"
#include "util/logger.hpp"

#include <chrono>
#include <random>
#include <vector>


constexpr std::size_t kInputSize{ 10 };
constexpr double kMinXY{ -100.0 };
constexpr double kMaxXY{ 100.0 };


int main()
{
	auto input = generatePoints(kInputSize, kMinXY, kMaxXY);
	removeDuplicatePoints(input);

	Logger angleLogger{ "steps/jarvis_march_angle_steps.csv" };	
	outputPoints(input, kLogInput, angleLogger);

	Points anglePoints{ jarvisMarchAngle(input, angleLogger) };

	outputPoints(anglePoints, kLogOutput, angleLogger);


	Logger crossProductLogger{ "steps/jarvis_march_cross_product_steps.csv" };
	outputPoints(input, kLogInput, crossProductLogger);

	Points crossProductPoints{ jarvisMarchCrossProduct(input, crossProductLogger) };

	outputPoints(crossProductPoints, kLogOutput, crossProductLogger);
}