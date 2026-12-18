#include "InstanceManager.h"
#include <algorithm>

namespace Iwanna {
	void GameInstance::instanceDestroy() { instanceDestroy(id); }

	void GameInstance::instanceDestroy(InstanceID target) {
		owner->instanceDestroy(target);
	}

	void GameInstance::createCherry(double px, double py, const Cherry::Settings& settings) {
		owner->context->createScriptedCherry(px, py, settings);
	}

	void GameInstance::createCherry(double px, double py, double bulletSpeed, double angle) {
		owner->context->createCherry(px, py, bulletSpeed, angle);
	}

	void InstanceManager::instanceDestroy(InstanceID id) {
		if (id.generation != generation) return;
		for (auto* list : { &active, &pending }) {
			for (auto& obj : *list) {
				if (obj->id == id) {
					obj->isDelete = true;
					return;
				}
			}
		}
	}

	void InstanceManager::update(const InstanceContext& frame) {
		context = &frame;
		// Freeze the roster before callbacks. Children wait for the next tick.
		for (auto& obj : pending) {
			if (!obj->isDelete) active.push_back(std::move(obj));
		}
		pending.clear();
		for (auto& obj : active) {
			obj->owner = this;
			obj->musicStep = frame.musicStep;
			if (!obj->created && !obj->isDelete) {
				obj->created = true;
				obj->create();
			}
		}
		for (auto& obj : active) {
			if (!obj->isDelete) {
				obj->update();

			}
		}

		// Destroy callbacks may remove earlier objects too.
		bool more;
		do {
			more = false;
			for (auto& obj : active) {
				if (obj->isDelete && obj->created) {
					obj->created = false;
					obj->destroy();
					more = true;
				}
			}
		} while (more);
		std::erase_if(active, [](const auto& obj) { return obj->isDelete; });
		context = nullptr;
	}

	void InstanceManager::draw() const {
		for (const auto& obj : active) {
			if (!obj->isDelete) obj->draw();
		}
	}

	void InstanceManager::reset() {
		// Restart silently without destruction shots, sounds or RNG consumption.
		active.clear();
		pending.clear();
		++generation;
		nextIndex = 1;
	}
}
