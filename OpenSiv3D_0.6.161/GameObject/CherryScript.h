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
	CherryCallback bindCherryScript(T script) {
		return [script = std::move(script)](Cherry& self, CherryEvent event) mutable {
			switch (event) {
			case CherryEvent::Create: script.create(self); break;
			case CherryEvent::Step: script.step(self); break;
			case CherryEvent::Destroy: script.destroy(self); break;
			}
		};
	}

	template<class T>
	CherryCallback makeCherryScript() {
		return bindCherryScript(T{});
	}
}
