#include "ObjCrossManager.h"
#include "ObjOpeningSight.h"

namespace Iwanna {
	void ObjCrossManager::create() {
		shots.reserve(60);
	}

	void ObjCrossManager::step() {
		// The sights have already updated their centers this frame.
		if (age == 0) {
			int32 source = 0;
			instances.forEachActive<ObjOpeningSight>([&](const ObjOpeningSight& sight) {
				fireCross(sight.center(), source++, 5, 15, 3, none, 1.0, crossAim);
			});
		}

		shots.remove_if([](const auto& shot) { return shot->retired || shot->hit; });
		if (shots.isEmpty()) {
			instanceDestroy();
			return;
		}

		// Advance everyone before testing contacts so simultaneous hits are symmetric.
		for (auto& shot : shots) {
			if (shot->remaining > 0 && --shot->remaining == 0) {
				shot->position = pos;
				shot->hit = true;
			}
			else {
				shot->position += shot->velocity;
			}
		}

		for (size_t i = 0; i < shots.size(); ++i) {
			auto& a = *shots[i];
			for (size_t j = i + 1; j < shots.size(); ++j) {
				auto& b = *shots[j];
				if (a.source == b.source || a.converging || b.converging) continue;
				const double contactDistance = a.radius + b.radius;
				if (a.position.distanceFromSq(b.position) <= contactDistance * contactDistance)
					a.hit = b.hit = true;
			}
		}
	}

	void ObjCrossManager::fireCross(const Vec2& origin, int32 source, int32 layers, int32 firstArrival, int32 arrivalGap,
		Optional<ColorF> tint, double shotScale, CrossAim aimMode) {
		if (shotScale <= 0.0) return;
		const Vec2 delta = pos - origin; // Manager position is the target at firing time.
		const bool aimed = aimMode == CrossAim::AtPlayer;
		const double aim = Atan2(-delta.y, delta.x) + (aimed ? 0.0 : Math::HalfPi * 0.5);
		for (int32 layer = 0; layer < layers; ++layer) {
			const int32 frames = Max(1, firstArrival + layer * arrivalGap);
			const double velocity = delta.length() / frames;
			for (int32 arm = 0; arm < 4; ++arm) {
				const double angle = aim + arm * Math::HalfPi;
				const bool converging = aimed && arm == 0;
				const Vec2 movement = converging ? delta / static_cast<double>(frames)
					: Vec2{ velocity * Math::Cos(angle), -velocity * Math::Sin(angle) };
				auto shot = std::make_shared<Shot>(Shot{ origin, movement, source, 10.0 * shotScale, converging ? frames : 0, converging });
				shots.push_back(shot);
				Cherry::Settings settings;
				settings.scale = shotScale;
				if (tint) {
					settings.textureName = U"sprCherryAllWhite";
					settings.color = *tint;
				}
				settings.manualCanPlayerKillControl = true;
				settings.scriptFactory = [shot] { return bindCherryScript(CrossCherry{ {}, shot }); };
				createCherry(origin.x, origin.y, settings);
			}
		}
	}

	void ObjCrossManager::CrossCherry::step(Cherry& self) {
		if (!self.canPlayerKill) {
			// Start falling one tick after contact so the centers coincide on arrival.
			if (self.gravity == 0.0) {
				self.speed = 2.0;
				self.dir = 90.0;
				self.gravity = 0.25;
				self.gravityDir = 270.0;
			}
			return;
		}
		self.pos = shot->position;
		if (!shot->hit) return;

		self.canPlayerKill = false;
		self.rotationSpeed = RandomBool() ? 9.0 : -9.0;
		self.setEffect(CherryEffect::ScaleOut, 32);
	}
}
