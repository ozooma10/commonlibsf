#pragma once

#include "RE/B/BSFixedString.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace RE
{
	class NiCamera;
}

namespace RE::BSMenu3D
{
	// Scene descriptor passed to BSMenu3D::Scene / UICellRenderer / MenuPaperDoll
	// constructors (proven on 1.16.244, osf-re ui.menu3d_paperdoll). Note that
	// `name` at +0x08 is a BSFixedString (pool entry pointer), NOT a raw char*.
	struct SceneDesc
	{
		float         unk00{ 1.0f };       // 00
		float         fovParam{ 0.0f };    // 04
		BSFixedString name{};              // 08
		std::uint32_t colorKey{ 0xFFFFFF }; // 10
		std::uint32_t unk14{ 0 };          // 14
	};
	static_assert(sizeof(SceneDesc) == 0x18);
	static_assert(offsetof(SceneDesc, name) == 0x08);
	static_assert(offsetof(SceneDesc, colorKey) == 0x10);

	// BSMenu3D::Scene (0x38 bytes, refcounted via std::_Ref_count_obj_alloc3 with
	// BSTHeapSTLAllocator; proven on 1.16.244, osf-re ui.menu3d_paperdoll).
	class Scene
	{
	public:
		void Refresh()
		{
			using func_t = void (*)(Scene*);
			static REL::Relocation<func_t> func{ ID::BSMenu3D::Scene::Refresh };
			func(this);
		}

		// members
		std::byte     pad00[0x18];      // 00
		NiCamera*     camera;           // 18
		std::byte     pad20[0x08];      // 20
		std::uint32_t handle;           // 28
		std::byte     pad2C[0x08];      // 2C
		std::uint8_t  compositeFlag;    // 34
		std::byte     pad35[0x03];      // 35
	};
	static_assert(sizeof(Scene) == 0x38);
	static_assert(offsetof(Scene, camera) == 0x18);
	static_assert(offsetof(Scene, handle) == 0x28);
	static_assert(offsetof(Scene, compositeFlag) == 0x34);

	// Trivially-destructible view of the engine's std::shared_ptr<BSMenu3D::Scene>
	// (allocated with BSTHeapSTLAllocator). Mutate ownership only through engine
	// helpers such as IMenu::PushScene / IMenu::ClearScenes.
	struct SceneSharedPtr
	{
		Scene* ptr{ nullptr };           // 00
		void*  controlBlock{ nullptr };  // 08
	};
	static_assert(sizeof(SceneSharedPtr) == 0x10);
	static_assert(std::is_trivially_destructible_v<SceneSharedPtr>);
}
