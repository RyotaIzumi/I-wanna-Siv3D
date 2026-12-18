#include "Chapter5Script.h"
#include "Chapter5Objects/ObjSpiral.h"
#include "Chapter5Objects/Cherries/ObjGravityCherry.h"
#include "Chapter5Patterns.h"
#include "../AvoidanceManager.h"

namespace Iwanna {
	void Chapter5Script::reset() {
		spiralID = {};
		const Vec2 center{ Global::windowWidth * 0.5, Global::windowHeight * 0.5 };
		constexpr int32 initialMoveSteps = 10;
		sights = Chapter5Patterns::makeSightRing(center, 160.0, 0, 10, initialMoveSteps,
			{ Palette::Red, Palette::Red,Palette::Red });
		// 色指定
		for (auto& sight : sights) {
			sight.setColors(Palette::Red, Palette::Red, ColorF(1.0,0.0));
			sight.setRotationEnabled(false);
		}

		constexpr double orbitEndRadius = 400.0;
		constexpr double orbitDegrees = 180.0;
		constexpr int32 orbitSteps = 60;
		for (auto& sight : sights) {
			sight.orbitTo(center, orbitEndRadius, orbitDegrees, orbitSteps, revealStep, EasingMoveType::EaseOut);
			sight.pulseStep = revealStep;
		}
	}

	void Chapter5Script::draw(int32 localStep) const {
		for (const auto& sight : sights) {
			Chapter5Patterns::drawSight(localStep, sight);
		}
	}

	void Chapter5Script::update(AvoidanceManager& manager, const Timeline& timeline, InstanceManager& instances) {
		// Advance with the previous settings before applying this step's events.
		for (auto& sight : sights) {
			sight.update(timeline.getCurrentStep());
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

			for (auto& sight : sights) {
				sight.setColors(Palette::Black, Palette::Black, Palette::Red);
				sight.setRotationEnabled(true);
			}
		});
	}
}
