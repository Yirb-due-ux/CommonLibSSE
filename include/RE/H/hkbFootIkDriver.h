#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "REL/ID.h"

namespace RE
{
	class hkaFootPlacementIkSolver;
	class hkQsTransform;
	class hkbContext;
	struct hkbGeneratorOutput;

	// Non-owning interface to the engine's SE driver.
	class alignas(0x10) hkbFootIkDriver
	{
	public:
		inline static constexpr REL::ID DoFootIkID{ 57850 };     // DoFootIk, SE 0x9F6360
		inline static constexpr REL::ID SetDisabledID{ 57855 };  // hkbFootIkDriver::setDisabled, SE 0x9F82C0
		inline static constexpr REL::ID SetTimeStepID{ 57856 };  // hkbFootIkDriver::setTimeStep, SE 0x9F82E0

		struct alignas(0x10) InternalLegData
		{
			std::byte                 unk00[0x20];  // 00
			hkaFootPlacementIkSolver* solver;       // 20 - Owned by the driver.
			std::byte                 unk28[8];     // 28
		};
		static_assert(offsetof(InternalLegData, solver) == 0x20);
		static_assert(sizeof(InternalLegData) == 0x30);

		// Even a disabled driver reads the live evaluation context and character setup.
		void DoFootIk(const hkbContext& a_context, hkbGeneratorOutput& a_output);
		void SetDisabled(bool a_disabled);
		void SetTimeStep(float a_seconds);
		// The driver can replace the legs and release their solvers during setup or reset.
		[[nodiscard]] const hkArray<InternalLegData>& GetInternalLegData() const;
		[[nodiscard]] static float                    GetSetupLengthScale(const hkQsTransform& a_worldFromModel);

		// SE 0x9FB43B allocates 0x50 bytes. 0x9F82C0 writes the byte, 0x9F82E0 the time step.
		std::byte    unk00[0x4A];
		bool         disabled;  // 4A
		std::uint8_t pad4B;
		float        timeStep;  // 4C

	private:
		hkbFootIkDriver() = delete;
		hkbFootIkDriver(const hkbFootIkDriver&) = delete;
		hkbFootIkDriver& operator=(const hkbFootIkDriver&) = delete;
		~hkbFootIkDriver() = delete;
	};
	static_assert(offsetof(hkbFootIkDriver, disabled) == 0x4A);
	static_assert(offsetof(hkbFootIkDriver, timeStep) == 0x4C);
	static_assert(sizeof(hkbFootIkDriver) == 0x50);
}
#endif
