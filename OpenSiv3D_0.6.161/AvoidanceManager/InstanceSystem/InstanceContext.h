#pragma once
#include <functional>
namespace Iwanna {
	struct InstanceContext {
		// x, y, speed, direction in degrees
		std::function<void(double, double, double, double)> createCherry;
	};
}
