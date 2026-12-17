#pragma once

#include "RE/B/BaseFormComponent.h"

namespace RE
{
	struct BIPED_MODEL
	{
	public:
		// members
		// Starfield 1.16.244 BGSBipedObjectForm::Load (0x1405BE684) reads 8 bytes
		// for 'BO64' directly into this+0x08 (high bits 35..37 are skin pieces).
		std::uint64_t bipedObjectSlots;  // 0
	};
	static_assert(sizeof(BIPED_MODEL) == 0x8);

	class BGSBipedObjectForm : public BaseFormComponent
	{
	public:
		SF_RTTI(BGSBipedObjectForm);

		~BGSBipedObjectForm() override;  // 00

		// override (BaseFormComponent)
		const BSFixedString& GetFormComponentType() const override;  // 01 - { return "BGSBipedObject_Component"; }
		void                 InitializeDataComponent() override;     // 02 - { return; }

		// members
		BIPED_MODEL bipedModelData;  // 08
	};
	static_assert(sizeof(BGSBipedObjectForm) == 0x10);
}
