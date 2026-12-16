#include "Chapter5Patterns.h"
#include "../SniperSight.h"
#include "../AvoidanceManager.h"
#include "../../GameObject/Cherries/Chapter5/Chapter5CherryBehaviors.h"

namespace Iwanna::Chapter5Patterns {
	namespace {
		Cherry::Settings makeCherrySettings(const ColorF& color, Cherry::Behavior behavior) {
			Cherry::Settings settings;
			settings.textureName = U"sprCherryAllWhite";
			settings.color = color;
			settings.behavior = std::move(behavior);
			return settings;
		}
	}

	Array<SightSettings> makeSightRing(const Vec2& center, double radius,
		int32 startStep, int32 stagger, int32 moveSteps, const Array<ColorF>& colors) {
		Array<SightSettings> result;
		if (colors.isEmpty()) return result;

		const double baseAngle = Random(0.0, Math::TwoPi);
		const double spacing = Math::TwoPi / colors.size();
		for (int32 i = 0; i < static_cast<int32>(colors.size()); ++i) {
			const double angle = baseAngle + i * spacing;
			const Vec2 offset{ radius * Math::Cos(angle), -radius * Math::Sin(angle) };
			result << SightSettings{ startStep + i * stagger, center, center + offset, colors[i], moveSteps };
		}
		return result;
	}

	void drawSight(int32 localStep, const SightSettings& sight) {
		const double alpha = sight.opacityAt(localStep);
		if (alpha <= 0.0) return;
		const int32 age = localStep - sight.startStep;
		const auto& style = sight.style;
		const int32 pulseAge = sight.pulseStep ? localStep - *sight.pulseStep : -1;
		const double pulse = pulseAge < 0 ? 0.0 : 1.0 - applyEasing(EasingMoveType::EaseOut,
			pulseAge / static_cast<double>(Max(style.pulseDurationStep, 1)));
		drawSniperSightAt(style, sight.positionAt(localStep), sight.centerColor.value_or(sight.color),
			1.0 + (style.pulseScale - 1.0) * pulse, age, alpha, -1, sight.rotation);
	}

	void spawnRadial(AvoidanceManager& manager, const Vec2& origin, const RadialSettings& settings) {
		for (int32 i = 0; i < settings.count; ++i) {
			const double angle = settings.angleOffset + 360.0 * i / settings.count;
			manager.createCherry(origin, makeCherrySettings(settings.color,
				Chapter5CherryBehaviors::makeLinear(settings.speed, angle)));
		}
	}

	void spawnAimedFan(AvoidanceManager& manager, const Vec2& origin, const AimedFanSettings& settings) {
		const auto player = manager.getPlayer();
		if (!player) {
			return;
		}

		// Aim once when firing; movement does not retain the player or manager.
		const Vec2 delta = player->pos - origin;
		const double aimAngle = Math::ToDegrees(Atan2(-delta.y, delta.x));
		for (int32 i = 0; i < settings.count; ++i) {
			const double offset = (i - (settings.count - 1) * 0.5) * settings.angleSpacing;
			manager.createCherry(origin, makeCherrySettings(settings.color,
				Chapter5CherryBehaviors::makeLinear(settings.speed, aimAngle + offset)));
		}
	}
}
