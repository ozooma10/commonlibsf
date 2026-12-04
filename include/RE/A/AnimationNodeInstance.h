#pragma once

#include <cstddef>
#include <cstdint>

namespace RE
{
	class AnimationNode;

	// Per-actor runtime instance of an authored AnimationNode (Starfield 1.16.244).
	class AnimationNodeInstance
	{
	public:
		SF_RTTI_VTABLE(AnimationNodeInstance);

		std::byte      pad00[0x18];    // 00
		AnimationNode* templateNode;   // 18
		std::byte      pad20[0x18];    // 20
		void*          clipData;       // 38
		std::byte      pad40[0x08];    // 40
		std::uint64_t  variantHash;    // 48
		std::byte      pad50[0x53];    // 50
		std::uint8_t   needsRebind;    // A3
		std::byte      padA4[0x04];    // A4
	};
	static_assert(offsetof(AnimationNodeInstance, templateNode) == 0x18);
	static_assert(offsetof(AnimationNodeInstance, clipData) == 0x38);
	static_assert(offsetof(AnimationNodeInstance, variantHash) == 0x48);
	static_assert(offsetof(AnimationNodeInstance, needsRebind) == 0xA3);
	static_assert(sizeof(AnimationNodeInstance) == 0xA8);
}
