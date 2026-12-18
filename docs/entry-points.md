# Function entry points

`RE/EntryPoints.h` pairs required Address Library IDs with their ABI and the
whole, position-independent instructions displaced on Steam 1.16.244.0. Use
`REL::InstallEntryHooks` at a quiescent startup point after allocating the
trampoline. See the [shared installer contract](../lib/commonlib-shared/docs/EntryHooks.md).

The two MenuPaperDoll entries, `InitFromNPC` and `ShouldAttachRef` require
134 bytes in total when no earlier hook is present. `SetLifeState` and
`ProcessPickRefUpdate` each need up to 33 more bytes. The scanner callback
receives the PickRefUpdateEvent sink subobject at +0x28, not the model base.

Verify the descriptors against a local clean executable and matching v5
Address Library from the repository root. No game or mod files are changed.

```powershell
xmake f -m releasedbg -y
xmake build commonlibsf-entry-point-tests
& ./build/windows/x64/releasedbg/commonlibsf-entry-point-tests.exe $starfieldExe $versionLibrary
```

The test resolves each ID and compares the copied bytes in `.text`. A new
runtime also needs independent disassembly and ABI review. Matching bytes
alone cannot establish instruction boundaries or calling conventions.
