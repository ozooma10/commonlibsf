#pragma once

#include "RE/B/BGSModelNode.h"
#include "RE/N/NiNode.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class BSFadeNode :
		public NiNode  // 000
	{
	public:
		SF_RTTI_VTABLE(BSFadeNode);

		// members
		std::byte               unk160[0x20];  // 160
		NiPointer<BGSModelNode> bgsModelNode;  // 180
		std::uint32_t           modelHandle;   // 188 - renderer Model handle
		std::byte               unk18C[0x34];  // 18C
	};
	static_assert(offsetof(BSFadeNode, bgsModelNode) == 0x180);
	static_assert(offsetof(BSFadeNode, modelHandle) == 0x188);
	static_assert(sizeof(BSFadeNode) == 0x1C0);
}
