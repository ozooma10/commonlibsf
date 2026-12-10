#pragma once

namespace RE
{
	class TESQuest;

	// Common base of quest aliases (reference, collection, location). Only the
	// members read by ReferenceAlias.GetReference (ID 117202) and
	// TESQuest::FindAliasIndex (ID 68420) are named.
	class __declspec(novtable) BGSBaseAlias
	{
	public:
		virtual ~BGSBaseAlias();  // 00

		// members
		std::byte     pad08[0x8];   // 08
		TESQuest*     owningQuest;  // 10
		std::byte     pad18[0x8];   // 18
		std::uint32_t aliasID;      // 20
	};
	static_assert(offsetof(BGSBaseAlias, owningQuest) == 0x10);
	static_assert(offsetof(BGSBaseAlias, aliasID) == 0x20);
}
