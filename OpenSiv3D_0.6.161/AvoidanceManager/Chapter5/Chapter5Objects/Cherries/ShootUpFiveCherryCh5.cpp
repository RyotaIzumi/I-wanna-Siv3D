#include "ShootUpFiveCherryCh5.h"
#include "../../../../GameObject/Cherry.h"

namespace Iwanna {
	void ShootUpFiveCherryCh5::create(Cherry& self) {
		self.setVisual(U"sprCherryFrameWhite", Palette::Skyblue);
		self.speed = 0;
	}

	void ShootUpFiveCherryCh5::step(Cherry& self) {

	}
}
