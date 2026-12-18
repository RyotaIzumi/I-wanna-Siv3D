#include "ShootUpFiveCherryCh5.h"
#include "../../../../GameObject/Cherry.h"

namespace Iwanna {
	void ShootUpFiveCherryCh5::create(Cherry& self) {
		self.setVisual(U"sprCherryFrameWhite", Palette::Skyblue);
		self.speed = 10;
		self.dir = 90;

		self.gravity = 0.8;
		self.gravityDir = 270;
	}

	void ShootUpFiveCherryCh5::step(Cherry& self) {

	}
}
