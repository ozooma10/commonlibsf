#pragma once

#include "RE/B/BSCoreTypes.h"

namespace RE::ShipCruise
{
	[[nodiscard]] inline bool IsActive()
	{
		static REL::Relocation<decltype(&IsActive)> func{ ID::ShipCruise::IsActive };
		return func();
	}

	[[nodiscard]] inline bool CanActivate()
	{
		static REL::Relocation<decltype(&CanActivate)> func{ ID::ShipCruise::CanActivate };
		return func();
	}

	// The normal start path checks CanActivate. The engine also accepts a forced start.
	inline void Start(bool a_force = false)
	{
		static REL::Relocation<decltype(&Start)> func{ ID::ShipCruise::Start };
		func(a_force);
	}

	[[nodiscard]] inline TESFormID GetCurrentCourse()
	{
		static REL::Relocation<const TESFormID*> course{ ID::ShipCruise::CurrentCourse };
		return *course;
	}

	// During Cruise, zero clears the course. Repeating the current target toggles autopilot.
	inline void SetCourse(TESFormID a_target)
	{
		static REL::Relocation<decltype(&SetCourse)> func{ ID::ShipCruise::SetCourse };
		func(a_target);
	}
}
