#pragma once

#include "RE/B/BSResourceServer.h"
#include "RE/N/NiAVObject.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace RE
{
	class TESNPC;
}

namespace RE::BSFaceGenUtils
{
	// Placeholder name for the refcounted face-texture resource handle stored in
	// the four global slots at ID::BSFaceGenUtils::CurrentFaceTextures (910760).
	// Proven at 0x140D8F149..0x140D8F1B0 and 0x140D8EFEA..0x140D8F057 on 1.16.244:
	//   - atomic refcount at +0x14 (lock xadd dword ptr [ptr + 0x14], 1)
	//   - release via vtable slot 1 (+0x08)
	class __declspec(novtable) TextureHandle
	{
	public:
		virtual ~TextureHandle() = default;  // 00
		virtual void Release() = 0;          // 01

		void IncRef() noexcept
		{
			_InterlockedIncrement(&refCount);
		}

		// members
		std::byte     pad08[0x0C];  // 08
		volatile long refCount;     // 14
	};
	static_assert(offsetof(TextureHandle, refCount) == 0x14);

	using FaceTextureSet = std::array<TextureHandle*, 4>;

	[[nodiscard]] inline FaceTextureSet GetCurrentFaceTextures() noexcept
	{
		static REL::Relocation<const FaceTextureSet*> slots{ ID::BSFaceGenUtils::CurrentFaceTextures };
		FaceTextureSet values{};
		std::memcpy(values.data(), slots.get(), sizeof(values));
		return values;
	}

	inline void RetainFaceTextures(const FaceTextureSet& a_textures) noexcept
	{
		for (auto* item : a_textures) {
			if (item) {
				item->IncRef();
			}
		}
	}

	inline void ReleaseFaceTextures(const FaceTextureSet& a_textures) noexcept
	{
		for (auto* item : a_textures) {
			if (item) {
				item->Release();
			}
		}
	}

	[[nodiscard]] inline bool IsFaceTexturePublicationIdle() noexcept
	{
		static REL::Relocation<std::uint8_t*> busy{ ID::BSFaceGenUtils::PublicationBusy };
		return *busy == 0;
	}

	// Placeholder name for the 0x48-byte face-texture composite carrier used by
	// CharGen / FaceGen (IDs 69637, 40952, 69597, 69633, 69634 on 1.16.244).
	// Only the proven offsets (+0x00 ownerRefCount, +0x08 request queue storage,
	// +0x38 requestCount) are surfaced.
	struct FaceTextureCompositeOutput
	{
		void Construct() noexcept
		{
			using func_t = void (*)(FaceTextureCompositeOutput*);
			static REL::Relocation<func_t> func{ ID::BSFaceGenUtils::CompositeOutputCtor };
			func(this);
		}

		void DestroyUnstartedRequests() noexcept
		{
			using func_t = void (*)(void*);
			static REL::Relocation<func_t> func{ ID::BSFaceGenUtils::CompositeRequestsDtor };
			func(requestsStorage.data());
		}

		void Submit(TESNPC* a_npc, bool a_arg3 = false) noexcept
		{
			using func_t = void (*)(TESNPC*, FaceTextureCompositeOutput*, void*, bool);
			static REL::Relocation<func_t> func{ ID::BSFaceGenUtils::SubmitFaceTextureComposite };
			static REL::Relocation<void*>  names{ ID::BSFaceGenUtils::FaceTextureNames };
			func(a_npc, this, names.get(), a_arg3);
		}

		[[nodiscard]] bool IsReady() noexcept
		{
			using func_t = bool (*)(FaceTextureCompositeOutput*);
			static REL::Relocation<func_t> func{ ID::BSFaceGenUtils::IsFaceTextureCompositeReady };
			return func(this);
		}

		void Finalize() noexcept
		{
			using func_t = void (*)(FaceTextureCompositeOutput*);
			static REL::Relocation<func_t> func{ ID::BSFaceGenUtils::FinalizeFaceTextureComposite };
			func(this);
		}

		// members
		std::uint32_t             ownerRefCount{ 0 };    // 00
		std::uint32_t             pad04{ 0 };            // 04
		std::array<std::byte, 48> requestsStorage{};     // 08
		std::uint32_t             requestCount{ 0 };     // 38
		std::array<std::byte, 12> tail{};                // 3C
	};
	static_assert(sizeof(FaceTextureCompositeOutput) == 0x48);
	static_assert(offsetof(FaceTextureCompositeOutput, ownerRefCount) == 0x00);
	static_assert(offsetof(FaceTextureCompositeOutput, requestsStorage) == 0x08);
	static_assert(offsetof(FaceTextureCompositeOutput, requestCount) == 0x38);

	// Authentic engine type (RTTI 844315, VTABLE 395718, ctor ID 40881, size 0xE0
	// allocated from BSResource::Server::Queue). Binds the four composited face
	// textures onto a face geometry node; accepts a null CharGen busy signal.
	class __declspec(novtable) UpdateFaceCustomizationTexturesNode :
		public BSResource::Server::NodeBase
	{
	public:
		SF_RTTI_VTABLE(BSFaceGenUtils__UpdateFaceCustomizationTexturesNode);

		static constexpr std::size_t kAllocSize = 0xE0;

		[[nodiscard]] static UpdateFaceCustomizationTexturesNode* ConstructAt(
			void*                 a_storage,
			NiAVObject&           a_geometry,
			const FaceTextureSet& a_textures,
			std::uint8_t*         a_busySignal = nullptr)
		{
			using func_t = UpdateFaceCustomizationTexturesNode* (*)(
				void*,
				NiAVObject*,
				TextureHandle* const*,
				TextureHandle* const*,
				TextureHandle* const*,
				TextureHandle* const*,
				std::uint8_t*);
			static REL::Relocation<func_t> func{ ID::BSFaceGenUtils::UpdateFaceCustomizationTexturesNodeCtor };
			return func(
				a_storage,
				&a_geometry,
				&a_textures[0],
				&a_textures[1],
				&a_textures[2],
				&a_textures[3],
				a_busySignal);
		}

		// Allocates, constructs, enqueues, and wakes BSResource::Server::Queue
		// for a face-texture bind task (mirrors ID 1015376 on 1.16.244).
		[[nodiscard]] static bool Enqueue(
			NiAVObject&           a_geometry,
			const FaceTextureSet& a_textures,
			std::uint8_t*         a_busySignal = nullptr)
		{
			auto* queue = BSResource::Server::Queue::GetSingleton();
			if (!queue) {
				return false;
			}
			auto* storage = queue->AllocateNode(kAllocSize);
			if (!storage) {
				return false;
			}
			auto* node = ConstructAt(storage, a_geometry, a_textures, a_busySignal);
			BSResource::Server::Ticket ticket{};
			queue->EnqueueNode(ticket, node);
			queue->Wake();
			return true;
		}
	};
}
