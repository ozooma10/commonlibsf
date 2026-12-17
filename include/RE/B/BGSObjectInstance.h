#pragma once

#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	class TBO_InstanceData;
	class TESForm;

	class BGSObjectInstance
	{
	public:
		BGSObjectInstance() = default;

		BGSObjectInstance(TESForm* a_object, TBO_InstanceData* a_instanceData)
		{
			ctor(a_object, a_instanceData);
		}

		[[nodiscard]] static BGSObjectInstance FromExisting(
			TESForm*                          a_object,
			BSTSmartPointer<TBO_InstanceData> a_instanceData) noexcept
		{
			BGSObjectInstance result{};
			result.object = a_object;
			result.instanceData = std::move(a_instanceData);
			return result;
		}

		// members
		TESForm*                          object{};        // 00
		BSTSmartPointer<TBO_InstanceData> instanceData{};  // 08

	private:
		BGSObjectInstance* ctor(TESForm* a_object, TBO_InstanceData* a_instanceData)
		{
			using func_t = decltype(&BGSObjectInstance::ctor);
			static REL::Relocation<func_t> func{ ID::BGSObjectInstance::ctor };
			return func(this, a_object, a_instanceData);
		}
	};
	static_assert(sizeof(BGSObjectInstance) == 0x10);

	template <class T>
	class BGSObjectInstanceT :
		public BGSObjectInstance
	{
	public:
		BGSObjectInstanceT(T* a_object, TBO_InstanceData* a_instanceData) :
			BGSObjectInstance(a_object, a_instanceData)
		{}
	};
}
