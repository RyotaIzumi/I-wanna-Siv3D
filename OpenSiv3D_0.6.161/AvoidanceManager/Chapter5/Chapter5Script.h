#pragma once
#include "../InstanceSystem/InstanceID.h"
#include "Chapter5Patterns.h"

namespace Iwanna {
	class AvoidanceManager;
	class Timeline;
	class InstanceManager;

	// Owns the chapter schedule; patterns and individual movement live elsewhere.
	class Chapter5Script {
		InstanceID spiralID;
		Array<Chapter5Patterns::SightSettings> sights;
	public:
		static constexpr int32 revealStep = 30;
		static constexpr int32 fadeSteps = 8;
		static constexpr int32 openingEnd = revealStep + fadeSteps;
		void reset();
		void draw(int32 localStep) const;
		void update(AvoidanceManager& manager, const Timeline& timeline, InstanceManager& instances);
	};
}
