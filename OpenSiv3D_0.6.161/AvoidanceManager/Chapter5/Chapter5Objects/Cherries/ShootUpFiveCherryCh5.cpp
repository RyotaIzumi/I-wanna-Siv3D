#include "ShootUpFiveCherryCh5.h"
#include "../../../../GameObject/Cherry.h"

namespace Iwanna {
	void ShootUpFiveCherryCh5::create(Cherry& self) {
		self.setVisual(U"sprCherryFrameWhite", Palette::Skyblue);
		self.setScale(2.5);
		self.speed = 10;
		self.dir = 90;

		self.gravity = 0.2;
		self.gravityDir = 270;

		self.rotationSpeed = Random(-5,5);

		self.setCanDeleteOutOfScreen(false);
	}

	void ShootUpFiveCherryCh5::step(Cherry& self) {
		if(self.pos.y >= 800) {
			self.setCanDeleteOutOfScreen(true);
		}
	}
}
