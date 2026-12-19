#pragma once
#include "../../InstanceSystem/InstanceManager.h"

namespace Iwanna {
	enum class CrossAim { AtPlayer, Offset45 };

	class ObjCrossManager final : public GameInstance {
		const CrossAim crossAim;

		struct Shot {
			Vec2 position, velocity;
			int32 source;
			double radius;
			int32 remaining;
			bool converging;
			bool hit = false;
			bool retired = false;
		};
		struct CrossCherry : CherryScript {
			std::shared_ptr<Shot> shot;
			void step(Cherry& self);
			void destroy(Cherry&) { shot->retired = true; }
		};

		const InstanceManager& instances;
		Array<std::shared_ptr<Shot>> shots;
		void create() override;
		void step() override;
		void fireCross(const Vec2& origin, int32 source, int32 layers, int32 firstArrival, int32 arrivalGap,
			Optional<ColorF> tint = none, double shotScale = 1.0, CrossAim aimMode = CrossAim::AtPlayer);

	public:
		explicit ObjCrossManager(const InstanceManager& owner, CrossAim aim = CrossAim::AtPlayer)
			: crossAim(aim), instances(owner) {}
	};
}
