#pragma once
#include "GameInstance.h"
#include "InstanceContext.h"
#include <memory>
#include <vector>

namespace Iwanna {
	class InstanceManager {
		friend class GameInstance;
		using List = std::vector<std::unique_ptr<GameInstance>>;
		List active, pending;
		std::uint64_t generation = 1, nextIndex = 1;
		const InstanceContext* context = nullptr;
	public:
		template<class T, class... Args>
		InstanceID instanceCreate(double x, double y, Args&&... args) {
			auto obj = std::make_unique<T>(std::forward<Args>(args)...);
			const InstanceID result{ nextIndex++, generation };
			GameInstance& base = *obj;
			base.id = result;
			base.x = x;
			base.y = y;
			pending.push_back(std::move(obj));
			return result;
		}

		template<class T, class F>
		void forEachActive(F&& visit) const {
			for (const auto& obj : active) {
				if (obj->isDelete || !obj->created) continue;
				if (const auto* match = dynamic_cast<const T*>(obj.get())) visit(*match);
			}
		}

		void instanceDestroy(InstanceID id);
		void update(const InstanceContext& frame);
		void draw() const;
		void reset();
	};

	template<class T>
	InstanceID GameInstance::instanceCreate(double px, double py) {
		return owner->instanceCreate<T>(px, py);
	}
}
