#include "RE/B/BSResourceEnums.h"

namespace RE::BSResource
{
	ID ID::FromPath(const char* a_path)
	{
		using func_t = void (*)(ID*, const char*);
		static REL::Relocation<func_t> func{ RE::ID::BSResource::MakeIDFromPath };
		ID result;
		func(&result, a_path);
		return result;
	}
}
