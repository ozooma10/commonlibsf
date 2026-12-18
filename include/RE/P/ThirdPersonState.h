#pragma once

#include <cstddef>

namespace RE
{
	// Partial TESCameraState view verified on Steam 1.16.244 (OSF RE, camera.state_machine).
	// Before casting the void* slot in PlayerCamera::cameraStates, verify the
	// ThirdPersonState vtable (ID 459751) and state ID (kThirdPerson, 20).
	//
	// Set targetZoomOffset after ForceThirdPerson resets the zoom on entry.
	// The engine eases currentZoomOffset toward it each frame using
	// fMouseWheelZoomSpeed (default 3.0/s). Direct writes bypass the scroll
	// handler's clamp to [0, 2]. Zero is the closest view.
	//
	// Compare headings modulo one turn. The engine can adjust the target by
	// one turn during easing. After the camera update, currentYaw already includes
	// free rotation. Camera-root framing can offset the final view slightly.
	class ThirdPersonState
	{
	public:
		// members (offsets verified against 1.16.244)
		std::byte unk00[0x224];          // 000 - vtable @ 0x00 (RVA 0x4d05bc8), refcount @ 0x40, stateId @ 0x50
		float     targetZoomOffset;      // 224 - zoom setpoint
		float     currentZoomOffset;     // 228 - eased zoom
		float     targetYaw;             // 22C - target heading in radians
		float     currentYaw;            // 230 - current heading in radians
		std::byte unk234[0x23C - 0x234]; // 234
		float     savedZoomOffset;       // 23C - zoom stash restored across POV toggles
		std::byte unk240[0x28A - 0x240]; // 240
		bool      zoomingInto1st;        // 28A - 3rd->1st collapse one-shot latch (cleared on state exit)
		// ... struct continues to >= 0x2e0 (remaining fields unmapped)
	};

	static_assert(offsetof(ThirdPersonState, targetZoomOffset) == 0x224);
	static_assert(offsetof(ThirdPersonState, currentZoomOffset) == 0x228);
	static_assert(offsetof(ThirdPersonState, targetYaw) == 0x22C);
	static_assert(offsetof(ThirdPersonState, currentYaw) == 0x230);
	static_assert(offsetof(ThirdPersonState, savedZoomOffset) == 0x23C);
	static_assert(offsetof(ThirdPersonState, zoomingInto1st) == 0x28A);
}
