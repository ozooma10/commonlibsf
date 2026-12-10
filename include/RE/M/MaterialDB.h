#pragma once

#include "RE/B/BSResourceEnums.h"
#include "RE/N/NiAVObject.h"

namespace RE::MaterialDB
{
	// A missing catalog entry returns zero.
	[[nodiscard]] inline std::uint32_t FindMaterialID(const BSResource::ID& a_key)
	{
		using func_t = std::uint32_t* (*)(std::uint32_t*, const BSResource::ID*);
		static REL::Relocation<func_t> func{ ID::MaterialDB::FindMaterialID };
		std::uint32_t result = 0;
		func(&result, &a_key);
		return result;
	}

	// Call during engine material setup. Returns true when the setter was issued for a geometry.
	inline bool SetGeometryMaterial(NiAVObject& a_object, std::uint32_t a_materialID)
	{
		auto* geometry = a_object.GetAsBSGeometry();
		if (!geometry || !a_materialID) {
			return false;
		}
		using func_t = void (*)(NiAVObject*, std::uint32_t);
		static REL::Relocation<func_t> func{ ID::BSGeometry::SetMaterial };
		func(geometry, a_materialID);
		return true;
	}
}
