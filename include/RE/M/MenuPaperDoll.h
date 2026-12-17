#pragma once

#include "RE/M/MemoryManager.h"
#include "RE/U/UICellRenderer.h"

#include <cstring>

namespace RE
{
	class BGSDefaultObject;
	class BGSKeyword;
	class MenuActor;
	class TESForm;
	class TESObjectREFR;

	class MenuPaperDoll :
		public UICellRenderer
	{
	public:
		SF_RTTI_VTABLE(MenuPaperDoll);

		virtual ~MenuPaperDoll();  // 00

		// Allocates zeroed engine storage for a MenuPaperDoll. Pair with
		// Construct(...) when a caller needs the pointer before the ctor runs.
		[[nodiscard]] static MenuPaperDoll* Allocate()
		{
			auto* mem = MemoryManager::GetSingleton()->Allocate(sizeof(MenuPaperDoll), 0x10, false);
			if (!mem) {
				return nullptr;
			}
			std::memset(mem, 0, sizeof(MenuPaperDoll));
			return static_cast<MenuPaperDoll*>(mem);
		}

		void Construct(
			BGSDefaultObject*          a_renderCellDO,
			TESForm*                   a_modeForm,
			const BSMenu3D::SceneDesc& a_sceneDesc,
			std::uint8_t               a_arg4 = 0)
		{
			using func_t = MenuPaperDoll* (*)(MenuPaperDoll*, BGSDefaultObject*, TESForm*, const BSMenu3D::SceneDesc*, std::uint8_t);
			static REL::Relocation<func_t> ctor{ ID::MenuPaperDoll::ctor };
			ctor(this, a_renderCellDO, a_modeForm, &a_sceneDesc, a_arg4);
		}

		// Allocates a MenuPaperDoll from the engine MemoryManager and runs the
		// native constructor (ID 91208). Call Destroy() when done.
		[[nodiscard]] static MenuPaperDoll* Create(
			BGSDefaultObject*          a_renderCellDO,
			TESForm*                   a_modeForm,
			const BSMenu3D::SceneDesc& a_sceneDesc,
			std::uint8_t               a_arg4 = 0)
		{
			auto* doll = Allocate();
			if (!doll) {
				return nullptr;
			}
			doll->Construct(a_renderCellDO, a_modeForm, a_sceneDesc, a_arg4);
			return doll;
		}

		// Invokes the native scalar deleting destructor (vtable slot 0 with flag 1).
		void Destroy()
		{
			using dtor_t = void* (*)(MenuPaperDoll*, std::uint32_t);
			auto* vtbl = *reinterpret_cast<dtor_t**>(this);
			vtbl[0](this, 1);
		}

		void Update()
		{
			using func_t = void (*)(MenuPaperDoll*);
			static REL::Relocation<func_t> func{ ID::MenuPaperDoll::Update };
			func(this);
		}

		void UpdateClearColor()
		{
			using func_t = void (*)(MenuPaperDoll*);
			static REL::Relocation<func_t> func{ ID::MenuPaperDoll::UpdateClearColor };
			func(this);
		}

		// members
		std::uint64_t  unk070;                // 070
		std::uint64_t  unk078;                // 078
		std::uint64_t  unk080;                // 080
		std::uint64_t  unk088;                // 088
		std::uint64_t  unk090;                // 090
		std::uint64_t  unk098;                // 098
		std::uint64_t  unk0A0;                // 0A0
		std::uint64_t  unk0A8;                // 0A8
		MenuActor*     menuActor;             // 0B0
		std::byte      pad0B8[0x0C];          // 0B8
		std::uint8_t   state;                 // 0C4 - 0 wait-cell, 1 wait-actor, 2 wait-3D, 3 framing
		std::byte      pad0C5[0xBB];          // 0C5
		float          rotation;              // 180 - yaw radians
		std::byte      pad184[0x1C];          // 184
		BGSKeyword*    unk1A0;                // 1A0
		TESObjectREFR* unk1A8;                // 1A8
	};
	static_assert(offsetof(MenuPaperDoll, menuActor) == 0xB0);
	static_assert(offsetof(MenuPaperDoll, state) == 0xC4);
	static_assert(offsetof(MenuPaperDoll, rotation) == 0x180);
	static_assert(offsetof(MenuPaperDoll, unk1A0) == 0x1A0);
	static_assert(sizeof(MenuPaperDoll) == 0x1B0);
}
