#pragma once

#include "RE/B/BSExtraData.h"

namespace RE
{
	class TESObjectCELL;

	// The persistent-cell fallback (RVA 512F00 on 1.16.244) reads the cell at +18.
	class ExtraPersistentCell : public BSExtraData
	{
	public:
		SF_RTTI_VTABLE(ExtraPersistentCell);
		SF_EXTRADATATYPE(PersistentCell);

		~ExtraPersistentCell() override;  // 00

		// members
		TESObjectCELL* persistentCell;  // 18
	};
	static_assert(sizeof(ExtraPersistentCell) == 0x20);
}
