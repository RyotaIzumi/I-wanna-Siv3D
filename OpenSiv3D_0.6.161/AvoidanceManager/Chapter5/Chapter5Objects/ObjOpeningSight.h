#pragma once
#include "../../InstanceSystem/GameInstance.h"
#include "../../SniperSight.h"
#include "Cherries/ObjSightCherry.h"

namespace Iwanna {
	class ObjOpeningSight final : public GameInstance {
		SniperSight sight;
		int32 reveal;
		bool revealed = false;
		std::shared_ptr<Array<SightPoint>> points = std::make_shared<Array<SightPoint>>();
		void create() override;
		void step() override;

	public:
		const Vec2& center() const { return pos; }
		ObjOpeningSight(const SniperSight& settings, int32 revealStep)
			: sight(settings), reveal(revealStep) {}
	};
}
