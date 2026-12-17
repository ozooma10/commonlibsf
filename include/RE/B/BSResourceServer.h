#pragma once

#include <array>
#include <cstddef>

namespace RE::BSResource::Server
{
	// Base class for queued resource/render-graph server nodes (RTTI/VTABLE
	// verified on Starfield 1.16.244: BSResource::Server::NodeBase, VTABLE 393509).
	class __declspec(novtable) NodeBase
	{
	public:
		SF_RTTI_VTABLE(BSResource__Server__NodeBase);

		virtual ~NodeBase();  // 00
	};

	struct alignas(16) Ticket
	{
		std::array<std::byte, 16> data{};
	};
	static_assert(sizeof(Ticket) == 0x10);
	static_assert(alignof(Ticket) == 0x10);

	// Placeholder interface name (non-polymorphic owner chain; no RTTI in this
	// call site). Vtable slot 2 (+0x10) wakes the server worker after enqueueing
	// a node (proven at 0x140D8F215..0x140D8F22F on Starfield 1.16.244).
	class __declspec(novtable) WakeSignal
	{
	public:
		virtual ~WakeSignal() = default;  // 00
		virtual void Unk_01() = 0;        // 01
		virtual void Wake() = 0;          // 02
	};

	// Placeholder name for the state object at Queue+0x30 (no RTTI). Only the
	// wake interface pointer at +0x238 is proven on 1.16.244.
	struct QueueState
	{
		std::byte   pad000[0x238];  // 000
		WakeSignal* wake;           // 238
	};
	static_assert(offsetof(QueueState, wake) == 0x238);

	// Placeholder name for the server queue subobject at (*Manager + 0x10).
	// Proven via BSFaceGenUtils::UpdateFaceCustomizationTexturesNode submission
	// (ID 1015376 -> alloc 137322, enqueue 137332, state+0x30 -> wake+0x238).
	class Queue
	{
	public:
		[[nodiscard]] static Queue* GetSingleton() noexcept
		{
			static REL::Relocation<std::byte**> manager{ ID::BSResource::Server::Manager };
			auto* root = *manager;
			return root ? reinterpret_cast<Queue*>(root + 0x10) : nullptr;
		}

		[[nodiscard]] void* AllocateNode(std::size_t a_size)
		{
			using func_t = void* (*)(Queue*, std::size_t);
			static REL::Relocation<func_t> func{ ID::BSResource::Server::AllocateNode };
			return func(this, a_size);
		}

		void EnqueueNode(Ticket& a_outTicket, NodeBase* a_node)
		{
			using func_t = void (*)(Queue*, Ticket*, NodeBase*);
			static REL::Relocation<func_t> func{ ID::BSResource::Server::EnqueueNode };
			func(this, &a_outTicket, a_node);
		}

		void Wake()
		{
			if (state && state->wake) {
				state->wake->Wake();
			}
		}

		// members
		std::byte   pad00[0x30];  // 00
		QueueState* state;        // 30
	};
	static_assert(offsetof(Queue, state) == 0x30);
}
