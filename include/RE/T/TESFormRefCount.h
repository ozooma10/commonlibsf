#pragma once

#include "RE/B/BaseFormComponent.h"

namespace RE
{
	struct TESFormRefCount : public BaseFormComponent
	{
	public:
		SF_RTTI(TESFormRefCount);

		// Starfield 1.16.244 packs three 21-bit refcounts + bit-42 destroying flag into refCount:
		//   bits [0..20]  strong/internal refcount  (mask 0x1FFFFF, unit 0x1)
		//   bits [21..41] external refcount         (mask 0x1FFFFF, unit 0x200000)
		//   bit  42       zero-strong/destroying    (0x40000000000)
		//   bits [43..63] total/allocation refcount (mask 0x1FFFFF, unit 0x80000000000)
		// Matches TESForm::DecRefCount (ID 38742, subtracts 1 then 0x0000080000200000) and
		// TESForm::DecExternalRefCount (ID 38743, subtracts 0x200000 then 0x80000000000).
		enum : std::uint64_t
		{
			kRefCountMask = 0x1FFFFFull,
			kExternalRefCountShift = 21,
			kDestroyingFlag = 1ull << 42,
			kTotalRefCountShift = 43,
			kIncExternalRefCountDelta = (1ull << kTotalRefCountShift) | (1ull << kExternalRefCountShift),
			kIncRefCountDelta = kIncExternalRefCountDelta | 1ull,
		};

		std::uint64_t IncExternalRefCount() const
		{
			REX::TAtomicRef myRefCount{ refCount };
			return myRefCount += kIncExternalRefCountDelta;
		}

		std::uint64_t IncRefCount() const
		{
			REX::TAtomicRef myRefCount{ refCount };
			return myRefCount += kIncRefCountDelta;
		}

		[[nodiscard]] std::uint64_t QRefCount() const
		{
			return refCount & kRefCountMask;
		}

		[[nodiscard]] std::uint64_t QExternalRefCount() const
		{
			return (refCount >> kExternalRefCountShift) & kRefCountMask;
		}

		[[nodiscard]] std::uint64_t QTotalRefCount() const
		{
			return (refCount >> kTotalRefCountShift) & kRefCountMask;
		}

		// members
		volatile mutable std::uint64_t refCount;  // 08
	};
	static_assert(sizeof(TESFormRefCount) == 0x10);
}
