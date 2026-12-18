#include "ObjGravityCherry.h"
#include "../../../../../GameObject/Cherry.h"

namespace Iwanna {
	void ObjGravityCherry::create(Cherry& self) {
		self.setVisual(U"sprCherryAllWhite", Palette::Orange);
		self.speed = 0; // This script moves pos directly.
		verticalSpeed = -8.0;
	}

	void ObjGravityCherry::step(Cherry& self) {
		verticalSpeed += 0.2;
		self.pos.y += verticalSpeed;
		if (self.getAge() >= 299) self.isDelete = true;
	}
}
