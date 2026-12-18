#pragma once

#include "REL/TEntryHook.h"
#include "RE/IDs.h"
#include "SFSE/Version.h"

namespace RE
{
	class Actor;
	class MenuPaperDoll;
	class TESNPC;
	class TESObjectCELL;
	class TESObjectREFR;
	enum class ACTOR_LIFE_STATE : std::uint32_t;
	enum class BSEventNotifyControl : std::uint32_t;
	struct PickRefUpdateEvent;
	template <class> class BSTEventSink;
	template <class> class BSTEventSource;
}

namespace RE::Entry
{
	// Whole, position-independent instructions verified on Steam 1.16.244.0.
	inline constexpr REL::EntryPoint<void(MenuPaperDoll*), 5> CreateMenuActor{
		ID::MenuPaperDoll::CreateMenuActor, SFSE::RUNTIME_SF_1_16_244, { 0x48, 0x89, 0x5C, 0x24, 0x18 }
	};
	inline constexpr REL::EntryPoint<void(MenuPaperDoll*), 5> CopyPlayerInventory{
		ID::MenuPaperDoll::CopyPlayerInventory, SFSE::RUNTIME_SF_1_16_244, { 0x40, 0x55, 0x53, 0x56, 0x57 }
	};
	// Forward the full incoming R8B value to the previous implementation.
	inline constexpr REL::EntryPoint<void(Actor*, TESNPC*, std::uint8_t), 5> InitFromNPC{
		ID::Actor::InitFromNPC, SFSE::RUNTIME_SF_1_16_244, { 0x48, 0x89, 0x5C, 0x24, 0x08 }
	};
	inline constexpr REL::EntryPoint<bool(TESObjectCELL*, TESObjectREFR*), 7> ShouldAttachRef{
		ID::TESObjectCELL::ShouldAttachRef, SFSE::RUNTIME_SF_1_16_244, { 0x48, 0x83, 0xEC, 0x28, 0x45, 0x32, 0xC0 }
	};
	inline constexpr REL::EntryPoint<void(Actor*, ACTOR_LIFE_STATE), 5> SetLifeState{
		ID::Actor::SetLifeState, SFSE::RUNTIME_SF_1_16_244, { 0x48, 0x8B, 0xC4, 0x55, 0x53 }
	};
	inline constexpr REL::EntryPoint<BSEventNotifyControl(BSTEventSink<PickRefUpdateEvent>*, const PickRefUpdateEvent*, BSTEventSource<PickRefUpdateEvent>*), 5> ProcessPickRefUpdate{
		ID::MonocleUIDataModel::ProcessPickRefUpdate, SFSE::RUNTIME_SF_1_16_244, { 0x48, 0x89, 0x5C, 0x24, 0x10 }
	};
}
