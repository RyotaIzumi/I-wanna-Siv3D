#pragma once
#include "../../../../../GameObject/CherryScript.h"

namespace Iwanna {
	struct ObjGravityCherry : CherryScript {
		double verticalSpeed = 0;
		void create(Cherry& self);
		void step(Cherry& self);
	};
}
