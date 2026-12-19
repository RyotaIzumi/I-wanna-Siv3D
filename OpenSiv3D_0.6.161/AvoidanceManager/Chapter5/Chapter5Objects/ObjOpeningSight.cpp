#include "ObjOpeningSight.h"
#include "../Chapter5Script.h"

namespace Iwanna {
	void ObjOpeningSight::create() {
		sight.setColors(Palette::Red, Palette::Red, ColorF{ 1.0, 0.0 });
		sight.setRotationEnabled(false);
		sight.orbitTo(pos, 400.0, 180.0, 60, reveal, EasingMoveType::EaseOut);
		sight.pulseStep = reveal;
		if (!line->player.expired()) createPlayerLine();
	}

	void ObjOpeningSight::createPlayerLine() {
		constexpr int32 count = 24;
		Cherry::Settings settings;
		settings.scale = 0.25;
		settings.color = ColorF{ 1.0, 0.15, 0.15, 0.65 };
		settings.textureName = U"sprCherryAllWhite";

		settings.canPlayerKill = false;
		settings.canDeleteOutOfScreen = false;
		settings.updateAfterPlayer = true;
		settings.depth = Chapter5Script::sightDepth + 100;
		for (int32 i = 0; i < count; ++i) {
			const double t = (i + 1.0) / (count + 1.0);
			settings.behavior = [link = std::weak_ptr<PlayerLine>{ line }, t, color = settings.color, fading = false](Cherry& self, int32) mutable {
				const auto state = link.lock();
				const auto player = state ? state->player.lock() : nullptr;
				if (!player) {
					self.isDelete = true;
					return;
				}
				if (!fading && state->fadeFrames > 0) {
					self.setEffect(CherryEffect::FadeOut, state->fadeFrames);
					fading = true;
				}
				const Vec2 delta = player->pos - state->center;
				self.pos = state->center + delta * t + Vec2{ 0, 1 };
				ColorF tint = color;
				tint.a *= delta.lengthSq() > 0.0 ? state->opacity : 0.0;
				self.setColor(tint);
			};
			createCherry(pos.x, pos.y, settings);
		}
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
		line->center = pos;
		line->opacity = sight.opacityAt(local);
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
