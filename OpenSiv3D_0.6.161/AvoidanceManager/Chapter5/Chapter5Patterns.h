#pragma once
#include <Siv3D.hpp>
#include "../SniperSight.h"

namespace Iwanna {
	class AvoidanceManager;

	namespace Chapter5Patterns {
		using SightSettings = SniperSight;

		Array<SightSettings> makeSightRing(const Vec2& center, double radius,
			int32 startStep, int32 stagger, int32 moveSteps, const Array<ColorF>& colors);
		void drawSight(int32 localStep, const SightSettings& sight);

		struct RadialSettings {
			int32 count = 12;
			double speed = 2.4;
			double angleOffset = 0.0;
			ColorF color = ColorF{ 0.95, 0.25, 0.35 };
		};

		struct AimedFanSettings {
			int32 count = 5;
			double speed = 3.0;
			double angleSpacing = 12.0;
			ColorF color = ColorF{ 0.15, 0.55, 0.95 };
		};

		void spawnRadial(AvoidanceManager& manager, const Vec2& origin,
			const RadialSettings& settings = RadialSettings{});
		void spawnAimedFan(AvoidanceManager& manager, const Vec2& origin,
			const AimedFanSettings& settings = AimedFanSettings{});
	}
}
