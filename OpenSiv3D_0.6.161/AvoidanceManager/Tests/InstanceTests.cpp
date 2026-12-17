// Standalone: cl /std:c++20 /EHsc Tests/InstanceTests.cpp InstanceSystem/InstanceManager.cpp
#include "../InstanceSystem/InstanceManager.h"
#include <cassert>
#include <random>
#include <array>

namespace {
	using namespace Iwanna;
	std::vector<int> events;
	std::mt19937 rng;

	struct Child : GameInstance {
		void create() override { events.push_back(4); }
		void step() override {
			events.push_back(5);
			createCherry(x, y, 3, rng() % 360);
		}
		void draw() const override { events.push_back(6); }
		void destroy() override { events.push_back(7); }
	};

	struct Probe : GameInstance {
		void step() override {
			assert(age == 0 && type == ObjectType::Instance);
			assert(x == 10 && y == 20 && speed == 0 && gravity == 0);
			x += 1;
			pos.y += 2;
			assert(pos.x == 11 && y == 22 && !intersects(*this));
			isDelete = true;
		}
		void destroy() override { events.push_back(8); }
	};

	struct Parent : GameInstance {
		void create() override { events.push_back(1); }
		void step() override {
			assert(age == 0);
			events.push_back(2);
			instanceCreate<Child>(x, y);
			instanceDestroy();
			instanceDestroy();
		}
		void destroy() override { events.push_back(3); }
	};
}

int main() {
	InstanceManager manager;
	InstanceID stale;
	auto run = [&]() {
		manager.reset();
		events.clear();
		rng.seed(1234);
		std::vector<std::array<double, 4>> shots;
		InstanceContext frame{ [&](double x, double y, double speed, double angle) {
			shots.push_back({ x, y, speed, angle });
		} };
		auto parent = manager.instanceCreate<Parent>(10, 20);
		manager.instanceDestroy(stale);
		stale = parent;
		manager.instanceDestroy(manager.instanceCreate<Child>(0, 0));
		manager.update(frame);
		manager.draw();
		assert((events == std::vector<int>{1, 2, 3}));
		auto other = manager.instanceCreate<Child>(30, 40);
		manager.update(frame);
		manager.draw();
		assert((events == std::vector<int>{1, 2, 3, 4, 4, 5, 5, 6, 6}));
		assert(shots.size() == 2 && shots[0][0] == 10 && shots[1][0] == 30);
		manager.instanceDestroy(other);
		manager.update(frame);
		assert(events.back() == 7 && shots.size() == 3);
		manager.instanceCreate<Parent>(0, 0);
		auto before = events;
		manager.reset();
		manager.update(frame);
		manager.draw();
		assert(events == before);
		return shots;
	};
	manager.instanceCreate<Probe>(10, 20);
	manager.update({});
	manager.update({});
	assert((events == std::vector<int>{8}));
	const auto recorded = run();
	assert(run() == recorded);
}
