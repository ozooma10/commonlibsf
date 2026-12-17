#pragma once

namespace RE
{
	class NiCamera;
	class NiPoint4;

	class alignas(0x10) NiUpdateData
	{
	public:
		// members
		float         delta = 0;           // 00
		float         unk04 = 0;           // 04
		NiCamera*     camera = nullptr;    // 08 - proven on 1.16.244 (MenuPaperDoll::Update 0x1415CBBD1 writes scene->camera here)
		NiPoint4*     unk10 = nullptr;     // 10
		NiPoint4*     unk18 = nullptr;     // 18
		std::uint64_t unk20 = 0;           // 20
		std::uint64_t unk28 = 0;           // 28
		std::uint64_t unk30 = 0;           // 30
		std::uint32_t flags = 0x10;        // 38
		std::uint32_t flags2 = 1;          // 3C
		std::uint32_t flags3 = 1;          // 40
		std::uint32_t unk44 = 0;           // 44
		float         unk48 = 0;           // 48
		std::uint32_t unk4C = 0;           // 4C
		float         unk50 = 0;           // 50
		float         unk54 = 0;           // 54
		float         unk58 = 0;           // 58
		std::uint32_t unk5C = 0;           // 5C
	};
	static_assert(offsetof(NiUpdateData, camera) == 0x08);
	static_assert(offsetof(NiUpdateData, flags) == 0x38);
	static_assert(sizeof(NiUpdateData) == 0x60);
}
