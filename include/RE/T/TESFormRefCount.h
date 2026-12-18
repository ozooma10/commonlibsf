#pragma once

#include "RE/B/BaseFormComponent.h"

namespace RE
{
	struct TESFormRefCount : public BaseFormComponent
	{
	public:
		SF_RTTI(TESFormRefCount);

		// Three 21-bit counts start at bits 0, 21 and 43. Bit 42 marks destruction.
		enum : std::uint64_t
		{
			kRefCountMask = 0x1FFFFF,
			kExternalRefCountIncrement = (1ULL << 21) | (1ULL << 43),
			kRefCountIncrement = kExternalRefCountIncrement | 1,
		};

		std::uint64_t IncExternalRefCount() const
		{
			REX::TAtomicRef myRefCount{ refCount };
			return myRefCount += kExternalRefCountIncrement;
		}

		std::uint64_t IncRefCount() const
		{
			REX::TAtomicRef myRefCount{ refCount };
			return myRefCount += kRefCountIncrement;
		}

		[[nodiscard]] std::uint64_t QRefCount() const
		{
			return refCount & kRefCountMask;
		}

		// members
		volatile mutable std::uint64_t refCount;  // 08
	};
	static_assert(sizeof(TESFormRefCount) == 0x10);
}
