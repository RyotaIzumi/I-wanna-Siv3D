// Standalone test with Cherry, HitBox, ObjGravityCherry, ObjOpeningSight and InstanceManager.
#include "../InstanceSystem/InstanceManager.h"
#include "../Chapter5/Chapter5Objects/Cherries/Sample/ObjGravityCherry.h"
#include "../Chapter5/Chapter5Objects/ObjOpeningSight.h"
#include <cassert>

namespace {
	using namespace Iwanna;
	void testGravity() {
		Cherry shot;
		shot.reset({ 400, 300 }, {});
		shot.speed = 10;
		shot.dir = 90;
		shot.gravity = 0.8;
		shot.gravityDir = 270;
		for (int t = 1; t <= 24; ++t) {
			shot.update();
			assert(Abs(shot.pos.x - 400) < 1e-8);
			assert(Abs(shot.pos.y - (300 - 10 * t + 0.4 * t * (t + 1))) < 1e-8);
			assert(shot.hitBox->getCenterPos() == shot.pos);
		}
		assert(shot.vspeed > 0);
		shot.reset({ 400, 300 }, {});
		shot.update();
		assert(shot.pos == Vec2(400, 300));
		shot.gravity = 1;
		shot.update();
		shot.update();
		assert(shot.pos == Vec2(403, 300));
		shot.gravity = 0;
		shot.update();
		assert(shot.pos == Vec2(405, 300));
	}

	void testOpeningSights() {
		InstanceManager manager;
		std::vector<std::unique_ptr<Cherry>> shots;
		InstanceContext frame;
		frame.createScriptedCherry = [&](double x, double y, const Cherry::Settings& settings) {
			shots.push_back(std::make_unique<Cherry>());
			shots.back()->reset({ x, y }, settings);
		};
		InstanceID first;
		for (int t = 0; t <= 100; ++t) {
			if (t == 0 || t == 10 || t == 20) {
				SniperSight sight{ t, { 400, 304 }, { 560, 304 }, Palette::Red, 10 };
				auto id = manager.instanceCreate<ObjOpeningSight>(400, 304, sight, 30);
				if (!t) first = id;
			}
			frame.musicStep = Global::startStep_Chapter5 + t;
			manager.update(frame);
			assert(shots.size() == (t < 10 ? 105u : t < 20 ? 210u : 315u));
			for (auto& shot : shots) {
				shot->update();
				assert(!shot->canPlayerKill && !shot->isOutOfScreen && !shot->isDelete);
			}
			if (t == 30) assert(shots[104]->pos.x == 560);
			if (t == 90) assert(Abs(shots[104]->pos.x) < 1e-6);
		}
		manager.instanceDestroy(first);
		manager.update(frame);
		for (size_t i = 0; i < shots.size(); ++i) {
			shots[i]->update();
			assert(shots[i]->isDelete == (i < 105));
		}
	}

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
	testGravity();
	testOpeningSights();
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
