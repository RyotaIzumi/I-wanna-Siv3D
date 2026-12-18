#pragma once
#include "../../../../InstanceSystem/InstanceManager.h"

namespace Iwanna {
	class ObjSpiral final : public GameInstance {
		double angle = 0;
		void create() override;
		void step() override;
		void draw() const override;
	};
}
