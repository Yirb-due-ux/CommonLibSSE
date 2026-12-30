#include "RE/H/hkbFootIkDriver.h"

#include "REL/Relocation.h"

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSIFootIkRaycastInterfaceDB.h"
#	include "RE/H/hkQsTransform.h"

namespace RE
{
	void hkbFootIkDriver::DoFootIk(const hkbContext& a_context, hkbGeneratorOutput& a_output)
	{
		using func_t = decltype(&hkbFootIkDriver::DoFootIk);
		static REL::Relocation<func_t> func{ DoFootIkID };
		func(this, a_context, a_output);
	}

	void hkbFootIkDriver::SetDisabled(bool a_disabled)
	{
		using func_t = decltype(&hkbFootIkDriver::SetDisabled);
		static REL::Relocation<func_t> func{ SetDisabledID };
		func(this, a_disabled);
	}

	void hkbFootIkDriver::SetTimeStep(float a_seconds)
	{
		using func_t = decltype(&hkbFootIkDriver::SetTimeStep);
		static REL::Relocation<func_t> func{ SetTimeStepID };
		func(this, a_seconds);
	}

	const hkArray<hkbFootIkDriver::InternalLegData>& hkbFootIkDriver::GetInternalLegData() const
	{
		using func_t = decltype(&hkbFootIkDriver::GetInternalLegData);
		static REL::Relocation<func_t> func{ REL::ID(57857) };  // GetInternalLegData, SE 0x9F82F0
		return func(this);
	}

	float hkbFootIkDriver::GetSetupLengthScale(const hkQsTransform& a_worldFromModel)
	{
		// The SE setup path reads the registered interface, which may differ from Bethesda's singleton.
		static REL::Relocation<BSIFootIkRaycastInterfaceDB**> registered{ REL::ID(520993) };  // Raycast provider, SE 0x2F51EB8
		auto*                                                 provider = *registered;
		return a_worldFromModel.scale.quad.m128_f32[0] * (provider ? provider->GetPhysicsToAnimConversionImpl() : 1.0f);
	}
}
#endif
