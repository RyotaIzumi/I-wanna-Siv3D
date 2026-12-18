// Standalone test with Cherry, HitBox, ObjGravityCherry and InstanceManager.
#include "../InstanceSystem/InstanceManager.h"
#include "../Chapter5/Chapter5Objects/Cherries/ObjGravityCherry.h"
#include <cassert>

namespace {
	using namespace Iwanna;
	int destroyed = 0;

	struct Probe : CherryScript {
		int count = 0;
		void create(Cherry& self) {
			assert(self.getAge() == 0);
			self.pos.x += 1;
		}
		void step(Cherry& self) {
			assert(self.getAge() == count);
			self.pos.x += ++count;
			if (count == 2) self.isDelete = true;
		}
		void destroy(Cherry&) {
			assert(count == 2);
			++destroyed;
		}
	};

	struct Launcher : GameInstance {
		void step() override {
			createCherry<ObjGravityCherry>(x, y);
			instanceDestroy();
		}
	};
}

// Siv3D requires this symbol even when the console test uses main().
void Main() {}

int main() {
	Cherry a, b;
	const Cherry::Settings settings{ .scriptFactory = &makeCherryScript<Probe> };
	a.reset({ 10, 20 }, settings);
	b.reset({ 10, 20 }, settings);
	assert(a.hitBox->getCenterPos().x == 11);
	a.update();
	a.update();
	b.update();
	assert(a.pos.x == 14 && a.isDelete && !a.canPlayerKill);
	assert(b.pos.x == 12 && !b.isDelete);
	a.deactivate();
	a.deactivate();
	b.deactivate(false);
	assert(destroyed == 1);
	a.reset({ 10, 20 }, settings);
	a.update();
	assert(a.pos == b.pos && !a.isDelete);
	a.deactivate(false);
	a.reset({ 10, 20 }, { .behavior = [](Cherry& c, int32) { c.speed = 3; } });
	a.update();
	assert(a.pos.x == 13);
	a.deactivate();
	assert(destroyed == 1);

	InstanceManager manager;
	auto replay = [&]() {
		manager.reset();
		manager.instanceCreate<Launcher>(400, 300);
		manager.update({ {}, [&](double x, double y, const Cherry::Settings& shot) {
			a.reset({ x, y }, shot);
		} });
		std::vector<double> path;
		for (int i = 0; i < 120 && !a.isOutOfScreen; ++i) {
			a.update();
			assert(a.hitBox->getCenterPos() == a.pos);
			path.push_back(a.pos.y);
		}
		assert(a.isOutOfScreen && path.front() == 292.2 && path[40] < path.front());
		a.deactivate();
		return path;
	};
	const auto first = replay();
	assert(first == replay());
}
