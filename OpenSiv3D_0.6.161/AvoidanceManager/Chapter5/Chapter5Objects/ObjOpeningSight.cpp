#include "ObjOpeningSight.h"
#include "../Chapter5Script.h"

namespace Iwanna {
	void ObjOpeningSight::create() {
		sight.setColors(Palette::Red, Palette::Red, ColorF{ 1.0, 0.0 });
		sight.setRotationEnabled(false);
		sight.orbitTo(pos, 400.0, 180.0, 60, reveal, EasingMoveType::EaseOut);
		sight.pulseStep = reveal;
	}

	void ObjOpeningSight::step() {
		const int32 local = musicStep - Global::startStep_Chapter5;
		sight.update(local);
		if (!revealed && local >= reveal) {
			sight.setColors(Palette::Black, Palette::Black, Palette::Red);
			sight.setRotationEnabled(true);
			revealed = true;
		}
		pos = sight.positionAt(local);
		const auto& style = sight.style;
		const double pulse = !revealed ? 0.0 : 1.0 - applyEasing(EasingMoveType::EaseOut,
			(local - reveal) / static_cast<double>(Max(style.pulseDurationStep, 1)));
		const double size = 1.0 + (style.pulseScale - 1.0) * pulse;

		const size_t previousCount = points->size();
		points->clear();
		forEachSightPoint([&](const Vec2& p, double scale, const ColorF& color) {
			const size_t index = points->size();
			points->push_back(SightPoint{ p, scale, color });
			if (index < previousCount) return;

			Cherry::Settings settings;
			settings.textureName = style.textureName;
			settings.canPlayerKill = false;
			settings.canDeleteOutOfScreen = false;
			settings.depth = Chapter5Script::sightDepth;
			settings.scriptFactory = [script = ObjSightCherry{ {}, points, index }] {
				return bindCherryScript(script);
			};
			createCherry(p.x, p.y, settings);
		}, style, pos, sight.centerColor.value_or(sight.color), size,
			local - sight.startStep, sight.opacityAt(local), -1, sight.rotation);
	}
}
