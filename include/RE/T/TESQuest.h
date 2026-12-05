#pragma once

#include "RE/B/BGSStoryManagerTreeForm.h"
#include "RE/B/BSLock.h"
#include "RE/B/BSPointerHandle.h"

namespace RE
{
	class BGSBaseAlias;
	class BGSStoryEvent;
	class TESObjectREFR;

	struct QUEST_DATA
	{
		// members
		float         questDelayTime;  // 0
		std::uint16_t flags;           // 4
		std::int8_t   priority;        // 6
		std::uint8_t  questType;       // 7
	};
	static_assert(sizeof(QUEST_DATA) == 0x8);

	class __declspec(novtable) TESQuest :
		public BGSStoryManagerTreeForm
	{
	public:
		SF_RTTI_VTABLE(TESQuest);
		SF_FORMTYPE(QUST);

		// 1.16.244 reference fills for one alias slot (quest+D8 entries), from
		// ReferenceAlias.GetReference (ID 117202) and RefCollectionAlias
		// GetCount/GetAt (117218, helper 68456). Handles are inline while
		// capacity is negative, otherwise heap-allocated.
		struct AliasFill
		{
			// Engine-owned storage; never constructed or destroyed here.
			AliasFill() = delete;
			~AliasFill() = delete;

			[[nodiscard]] std::span<const BSPointerHandle<TESObjectREFR>> handles() const noexcept
			{
				return { capacity < 0 ? inlineHandles : heapHandles, size };
			}

			// members
			std::uint32_t size;      // 00
			std::uint32_t pad04;     // 04
			std::int32_t  capacity;  // 08
			std::uint32_t pad0C;     // 0C
			union
			{
				BSPointerHandle<TESObjectREFR>  inlineHandles[2];
				BSPointerHandle<TESObjectREFR>* heapHandles;
			};  // 10
		};
		static_assert(sizeof(AliasFill) == 0x18);

		~TESQuest() override;  // 00

		// Maps an alias ID to its slot in aliases/aliasFills; 0xFFFFFFFF if
		// absent. Hold aliasLock for reading across the call and slot use.
		[[nodiscard]] std::uint32_t FindAliasIndex(std::uint32_t a_aliasID) const
		{
			using func_t = decltype(&TESQuest::FindAliasIndex);
			static REL::Relocation<func_t> func{ ID::TESQuest::FindAliasIndex };
			return func(this, a_aliasID);
		}

		[[nodiscard]] bool IsStageDone(std::uint16_t a_stage) const
		{
			using func_t = decltype(&TESQuest::IsStageDone);
			static REL::Relocation<func_t> func{ ID::TESQuest::IsStageDone };
			return func(this, a_stage);
		}

		// members
		std::byte               pad038[0x58];    // 038
		BGSBaseAlias**          aliases;         // 090 - indexed by FindAliasIndex
		std::byte               pad098[0x40];    // 098
		AliasFill*              aliasFills;      // 0D8 - indexed by FindAliasIndex
		mutable BSReadWriteLock aliasLock;       // 0E0
		std::byte               pad0E8[0x20];    // 0E8
		QUEST_DATA              data;            // 108
		std::byte               pad110[0x220];   // 110
		BGSStoryEvent*          startEventData;  // 330
	};
	static_assert(offsetof(TESQuest, aliases) == 0x90);
	static_assert(offsetof(TESQuest, aliasFills) == 0xD8);
	static_assert(offsetof(TESQuest, aliasLock) == 0xE0);
	static_assert(offsetof(TESQuest, data) == 0x108);
	static_assert(offsetof(TESQuest, startEventData) == 0x330);
}
