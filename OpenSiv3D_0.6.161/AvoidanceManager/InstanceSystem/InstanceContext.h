#pragma once
#include "../../GameObject/Cherry.h"
namespace Iwanna {
	struct InstanceContext {
		// x, y, speed, direction in degrees
		std::function<void(double, double, double, double)> createCherry;
		std::function<void(double, double, const Cherry::Settings&)> createScriptedCherry;
		int32 musicStep = 0;
	};
}
