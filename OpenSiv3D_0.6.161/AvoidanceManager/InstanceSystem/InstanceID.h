#pragma once
#include <cstdint>
namespace Iwanna {
	struct InstanceID {
		std::uint64_t index = 0, generation = 0;
		bool operator==(const InstanceID&) const = default;
	};
}
