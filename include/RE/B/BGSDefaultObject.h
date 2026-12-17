#pragma once

#include "RE/B/BGSEditorID.h"
#include "RE/T/TESForm.h"

namespace RE
{
	class BGSDefaultObject : public TESForm
	{
	public:
		SF_RTTI_VTABLE(BGSDefaultObject);
		SF_FORMTYPE(DFOB);

		~BGSDefaultObject() override;  // 00

		[[nodiscard]] static BGSDefaultObject* GetMenuContainerPaperDollRenderCell() noexcept
		{
			static REL::Relocation<BGSDefaultObject*> record{ ID::BGSDefaultObject::MenuContainerPaperDollRenderCell };
			return record.get();
		}

		// members
		BGSEditorID                        formEditorID;  // 30
		TESForm*                           object;        // 40
		REX::TEnum<FormType, std::uint8_t> objectType;    // 48
	};
	static_assert(sizeof(BGSDefaultObject) == 0x58);
}
