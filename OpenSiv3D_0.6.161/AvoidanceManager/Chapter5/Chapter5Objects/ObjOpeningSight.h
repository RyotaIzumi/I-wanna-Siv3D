#pragma once
#include "../../InstanceSystem/GameInstance.h"
#include "../../SniperSight.h"
#include "Cherries/ObjSightCherry.h"

namespace Iwanna {
	class ObjOpeningSight final : public GameInstance {
		struct PlayerLine {
			std::weak_ptr<GameObject> player;
			Vec2 center{ 0, 0 };
			double opacity = 1.0;
			int32 fadeFrames = 0;
		};
		std::shared_ptr<PlayerLine> line = std::make_shared<PlayerLine>();
		void createPlayerLine();
		SniperSight sight;
		int32 reveal;
		bool revealed = false;
		std::shared_ptr<Array<SightPoint>> points = std::make_shared<Array<SightPoint>>();
		void create() override;
		void step() override;

	public:
		void fadeOutPlayerLine(int32 frames = 20) const {
			line->fadeFrames = Max(1, frames);
		}
		const Vec2& center() const { return pos; }
		ObjOpeningSight(const SniperSight& settings, int32 revealStep, const std::shared_ptr<GameObject>& player = nullptr)
			: sight(settings), reveal(revealStep) { line->player = player; }
	};
}
