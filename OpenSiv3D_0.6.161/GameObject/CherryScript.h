#pragma once
#include <functional>

namespace Iwanna {
	class Cherry;

	// One value per shot. Scripts can omit events they do not need.
	struct CherryScript {
		void create(Cherry&) {}
		void step(Cherry&) {}
		void destroy(Cherry&) {}
	};

	enum class CherryEvent { Create, Step, Destroy };
	using CherryCallback = std::function<void(Cherry&, CherryEvent)>;

	template<class T>
	CherryCallback makeCherryScript() {
		return [script = T{}](Cherry& self, CherryEvent event) mutable {
			switch (event) {
			case CherryEvent::Create: script.create(self); break;
			case CherryEvent::Step: script.step(self); break;
			case CherryEvent::Destroy: script.destroy(self); break;
			}
		};
	}
}
