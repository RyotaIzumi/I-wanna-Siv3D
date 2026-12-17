#include "ObjSpiral.h"
#include <Siv3D.hpp>

namespace Iwanna {
	void ObjSpiral::create() {
		angle = 90;
	}

	void ObjSpiral::step() {
		if (age % 10 == 0) {
			for (int i = 0; i < 8; ++i) {
				createCherry(x, y, 3.0, angle + 45.0 * i);
			}
			angle += 12;
		}
	}

	void ObjSpiral::draw() const {
		Circle{ x, y, 10 }.drawFrame(2, Palette::Red);
	}
}
