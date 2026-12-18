#pragma once
#include "../../../../GameObject/Cherry.h"

namespace Iwanna {
	struct SightPoint {
		Vec2 position;
		double scale;
		ColorF color;
	};

	struct ObjSightCherry : CherryScript {
		std::weak_ptr<Array<SightPoint>> points;
		size_t index;

		void step(Cherry& self) {
			const auto frame = points.lock();
			if (!frame || index >= frame->size()) {
				self.isDelete = true;
				return;
			}
			const auto& point = (*frame)[index];
			// Cherry::draw offsets the sprite one pixel upward.
			self.pos = point.position + Vec2{ 0, 1 };
			self.setScale(point.scale);
			self.setColor(point.color);
		}
	};
}
