#include "RE/EntryPoints.h"
#include "RE/Starfield.h"

#include <Windows.h>

// Inspect local fixtures without launching the game or loading its imports.
int wmain(int argc, wchar_t** argv)
{
	if (argc != 3) {
		std::fputs("Usage: commonlibsf-entry-point-tests Starfield.exe versionlib-1-16-244-0.bin\n", stderr);
		return 2;
	}

	const auto runtime = REL::GetFileVersion(std::wstring_view{ argv[1] });
	std::ifstream library{ std::filesystem::path{ argv[2] }, std::ios::binary };
	// Address Library v5 stores a flat RVA array after its 96-byte header.
	std::array<std::uint32_t, 24> header{};
	if (!library.read(reinterpret_cast<char*>(header.data()), sizeof(header)) || header[0] != 5 ||
		!runtime || !std::equal(runtime->begin(), runtime->end(), header.begin() + 1)) {
		std::fputs("Missing or incompatible executable and Address Library fixtures\n", stderr);
		return 2;
	}
	const auto image = LoadLibraryExW(argv[1], nullptr, DONT_RESOLVE_DLL_REFERENCES);
	if (!image) {
		std::fputs("Cannot map Starfield.exe\n", stderr);
		return 2;
	}
	const REX::FModule module{ reinterpret_cast<REX::W32::HMODULE>(image) };
	const auto text = module.GetSection(".text");
	bool passed = true;
	const auto verify = [&](const auto& entry) {
		const auto id = entry.id.id();
		std::uint32_t rva{};
		library.seekg(sizeof(header) + id * sizeof(rva));
		const bool read = static_cast<bool>(library.read(reinterpret_cast<char*>(&rva), sizeof(rva)));
		const auto address = module.GetBaseAddress() + rva;
		const bool ok = read && id < header.back() && *runtime == entry.runtime &&
		                address >= text.GetAddress() && address + entry.displaced.size() <= text.GetAddress() + text.GetSize() &&
		                std::memcmp(reinterpret_cast<const void*>(address), entry.displaced.data(), entry.displaced.size()) == 0;
		std::printf("ID %llu RVA %08X (%zu bytes) %s\n", id, rva, entry.displaced.size(), ok ? "PASS" : "FAIL");
		passed &= ok;
	};
	verify(RE::Entry::CreateMenuActor);
	verify(RE::Entry::CopyPlayerInventory);
	verify(RE::Entry::InitFromNPC);
	verify(RE::Entry::ShouldAttachRef);
	verify(RE::Entry::SetLifeState);
	verify(RE::Entry::ProcessPickRefUpdate);
	FreeLibrary(image);
	return passed ? 0 : 1;
}
