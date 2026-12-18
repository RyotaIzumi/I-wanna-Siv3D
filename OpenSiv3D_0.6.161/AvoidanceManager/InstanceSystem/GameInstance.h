#pragma once
#include "../../GameObject/GameObject.h"
#include "InstanceID.h"
#include "../../GameObject/Cherry.h"
namespace Iwanna {
	class InstanceManager;

	class GameInstance : public GameObject {
		friend class InstanceManager;
		InstanceManager* owner = nullptr;
		bool created = false;

		void update() final {
			step();
			++age;
		}
		void onCollision(GameObject&) override {}

	protected:
		InstanceID id;
		int32 musicStep = 0;
		// Keep script coordinates bound to GameObject::pos.
		double& x = pos.x;
		double& y = pos.y;
		std::uint64_t age = 0;

		virtual void create() {}
		virtual void step() {}
		void draw() const override {}
		virtual void destroy() {}

		void instanceDestroy();
		void instanceDestroy(InstanceID target);
		template<class T> InstanceID instanceCreate(double px, double py);
		void createCherry(double px, double py, const Cherry::Settings& settings);
		template<class T>
		void createCherry(double px, double py) {
			createCherry(px, py, Cherry::Settings{ .scriptFactory = &makeCherryScript<T> });
		}
		void createCherry(double px, double py, double bulletSpeed, double angle);
	public:
		GameInstance() {
			type = ObjectType::Instance;
			pos = Vec2{ 0, 0 };
			hspeed = vspeed = speed = direction = gravity = 0.0;
		}

		GameInstance(const GameInstance&) = delete;
		GameInstance& operator=(const GameInstance&) = delete;
		~GameInstance() override = default;
	};
}
