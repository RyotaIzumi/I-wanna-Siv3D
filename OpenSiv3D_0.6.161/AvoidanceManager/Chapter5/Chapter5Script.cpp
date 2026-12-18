#include "Chapter5Script.h"
#include "Chapter5Objects/ObjOpeningSight.h"
#include "Chapter5Objects/ObjSpiral.h"
#include "Chapter5Objects/Cherries/ObjGravityCherry.h"
#include "Chapter5Patterns.h"
#include "../AvoidanceManager.h"

namespace Iwanna {
	void Chapter5Script::reset() {
		spiralID = {};
		const Vec2 center{ Global::windowWidth * 0.5, Global::windowHeight * 0.5 };
		constexpr int32 initialMoveSteps = 10;
		openingSights = Chapter5Patterns::makeSightRing(center, 160.0, 0, 10, initialMoveSteps,
			{ Palette::Red, Palette::Red,Palette::Red });
	}

	void Chapter5Script::update(AvoidanceManager& manager, const Timeline& timeline, InstanceManager& instances) {
		for (const auto& sight : openingSights) {
			timeline.at(sight.startStep, [&]() {
				instances.instanceCreate<ObjOpeningSight>(sight.from.x, sight.from.y, sight, revealStep);
			});
		}

		// Schedule times are music steps relative to the start of Chapter 5.
		constexpr bool enableGravityCherrySample = true;
		if constexpr (enableGravityCherrySample) {
			timeline.at(100, [&]() {
				manager.createCherry<ObjGravityCherry>(400, 300);
			});
		}

		constexpr bool enableSpiralSample = true;
		if constexpr (enableSpiralSample) {
			timeline.at(100, [&]() {
				spiralID = instances.instanceCreate<ObjSpiral>(400, 160);
			});
			timeline.at(300, [&]() {
				instances.instanceDestroy(spiralID);
			});
		}
		timeline.at(0, [&]() {
			manager.fadeOut(0);
		});

		timeline.at(revealStep, [&]() {
			manager.fadeIn(fadeSteps);
			manager.flash(fadeSteps, ColorF{ 1, 1, 1,0.6 });
		});
	}
}
