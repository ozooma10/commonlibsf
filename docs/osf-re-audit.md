# OSF reverse-engineering audit

Compared the four native consumers with CommonLibSF `forge` at `5a62dc6` and
`libxse/main` at `883bfa9`. The binary checks below use the Steam
Starfield 1.16.244.0 executable and its matching v21 Address Library. RVAs
are relative to that executable. Gameplay observations come from the cited
investigations.

| Consumer | Additions for upstream review | Related work already in libxse |
| --- | --- | --- |
| OSF Settings | Input queue append 124084 calls `ControlMap::TranslateEvent` 124140 at RVA `22DAC60`. The queue owns the event and holds its write lock across translation. [Dispatch investigation](https://github.com/ozooma10/osf-re/blob/4fc5b2b/Investigations/Responses/2026-09-15-native-hotkeys-dispatch-notes.md) | Native input and rebinding interfaces landed in [PR 49](https://github.com/libxse/commonlibsf/pull/49). |
| OSF UI | Menu flag bit 10 excludes the menu from the save-blocking count at `UI+4C8`. World Screens uses a 12-byte resource key, MaterialDB lookup and a geometry material setter. Engine caller 37782 calls 137049, 129165 and 147289 in that order and checks the ID before applying it. Setup-time captures verified independent materials and restoration. [Menu evidence](https://github.com/ozooma10/osf-re/blob/4fc5b2b/tools/ghidra/context_repo/modules/ui.menu_flags.json) · [Material evidence](https://github.com/ozooma10/osf-re/blob/4fc5b2b/tools/ghidra/context_repo/modules/rendering.reference_material_binding.json) | The D3D12 renderer and Scaleform integration already landed in [PR 31](https://github.com/libxse/commonlibsf/pull/31) and [PR 47](https://github.com/libxse/commonlibsf/pull/47). |
| OSF Animation | Graph notification slot 1 consumes a boolean in R8B. The node factory allocates 0xA8 bytes. Input-event RTTI, queue strides and producers confirm mouse deltas and thumbstick axes. Save deletion, save request processing, compact-reference decoding and navmesh queries have identifiable native entries. [Graph evidence](https://github.com/ozooma10/osf-re/blob/4fc5b2b/Investigations/Requests/2026-06-15-clip-selection-consumption-gate.md) · [Save evidence](https://github.com/ozooma10/osf-re/blob/4fc5b2b/tools/ghidra/context_repo/modules/engine.save_load.json) · [Navmesh evidence](https://github.com/ozooma10/osf-re/blob/4fc5b2b/tools/ghidra/context_repo/modules/world.navmesh_query.json) | The subtitle source IDs 86874 and 86875 landed in [PR 35](https://github.com/libxse/commonlibsf/pull/35). Forge had reverted both to zero. |
| CruiseFromStarmap | Shipboard Cruise has native eligibility, start, active and course operations. The course setter reads and writes FormID global 1141339. Menu offset 0x1240 holds different active states. The primary vtable distinguishes galaxy state 446425 from system state 447180. System state holds the displayed system at +0xA10 and selected identity at +0xA1C. [Shipboard caller](https://github.com/ozooma10/cruise-from-starmap/blob/fc95370/src/Starfield/ShipboardCruiseBridge.cpp) · [Station and satellite captures](https://github.com/ozooma10/cruise-from-starmap/blob/c21cc8d/v2/REMOTE_SYSTEM_NATIVE_EVIDENCE.md) | Planet knowledge and scan bindings landed in [PR 43](https://github.com/libxse/commonlibsf/pull/43). The separate Starmap Cruise Target project implements its tap/hold interaction in Scaleform. [Content implementation](https://github.com/ozooma10/starmap-cruise-target/blob/1071b89/README.md) |

## Wwise correction

ID 150401 registers an `AkGameObjectID`. At RVA `F19974` the engine allocates
a new object ID, passes it to 150401 at `F19984`, checks for success and
records the object. Teardown calls 150436 at `F19AB5`. The forge
`AkSoundEngine::StopAll` wrapper called the registration entry. The public
bindings now use `RegisterGameObj` and `UnregisterGameObj`. Stopping an
individual voice uses `StopPlayingID` with the playing ID returned by
`PostEvent`. An object-wide stop still needs its own verified entry.
[Role emitter implementation](https://github.com/ozooma10/osf-animation/blob/8ac24bde/src/Audio/RoleEmitters.cpp)

## Existing forge work for separate upstream review

- **Settings** — Custom mapping load/apply and the gameplay-option commit pair
  extend the input support already in main. The parser and mapping format have
  local interface tests. [ControlMap notes](control-map.md)
- **UI** — Translation registration and the additional render-pass helpers
  are present on forge. Individual renderer helpers have different levels of
  runtime coverage. [Translation notes](translation-registration.md)
- **Animation** — The rig buffer count at `BGSModelNode+0x78` already has a
  field on forge. The consumer still reads it by offset. Free-fly camera state
  has further position, rotation and transition evidence for a dedicated camera
  change. [Graph consumer](https://github.com/ozooma10/osf-animation/blob/8ac24bde/src/Animation/Graph.cpp) · [Camera investigation](https://github.com/ozooma10/osf-re/blob/4fc5b2b/tools/ghidra/context_repo/modules/camera.state_machine.json)
- **Starmap** — The guarded galaxy body resolvers, route snapshot, galaxy
  selection and ship HUD target helpers on forge are dependencies for a full
  navigation contribution. Satellite row 124799 yields a borrowed pointer
  valid under the ComponentDB guard. The mod copies the row before the guard
  ends. [Body resolution caller](https://github.com/ozooma10/cruise-from-starmap/blob/fc95370/src/Starfield/StarfieldBodyResolutionSource.cpp)

## Verification

The MSVC x64 build and all 33 checks in the control-map and translation test
programs passed. Six translation units from the four mods compiled against the
updated public headers. A linked consumer with mock relocations checked the
starmap state views, Cruise calls, Wwise registration pair, material-key lookup
and input translation. Engine behavior is supported by the 1.16.244.0 binary
and the earlier gameplay captures cited above. No fresh game session was run.
