#pragma once

#include "RE/B/BSExtraData.h"
#include "RE/B/BSPointerHandle.h"

namespace RE
{
	class TESObjectREFR;

	// Only the member GetTeleportCell (RVA 2075100 -> 2CDFD0 on 1.16.244) reads.
	struct DoorTeleportData
	{
		// members
		std::byte                      pad00[0x8];  // 00
		BSPointerHandle<TESObjectREFR> linkedDoor;  // 08
	};
	static_assert(offsetof(DoorTeleportData, linkedDoor) == 0x8);

	class ExtraTeleport : public BSExtraData
	{
	public:
		SF_RTTI_VTABLE(ExtraTeleport);
		SF_EXTRADATATYPE(Teleport);

		~ExtraTeleport() override;  // 00

		// members
		DoorTeleportData* teleportData;  // 18
	};
	static_assert(sizeof(ExtraTeleport) == 0x20);
}
