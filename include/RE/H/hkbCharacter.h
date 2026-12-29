#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkRefVariant.h"
#include "RE/H/hkReferencedObject.h"
#include "RE/H/hkStringPtr.h"

namespace RE
{
	class hkQsTransform;
	class hkbBehaviorGraph;
	class hkbCharacterSetup;
	class hkbEventQueue;
	class hkbProjectData;
	class hkbRagdollDriver;

	class hkbCharacter : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbCharacter;
		inline static constexpr auto VTABLE = VTABLE_hkbCharacter;

		~hkbCharacter() override;  // 00

		// add
		virtual void Unk_03(void);  // 03
		virtual void Unk_04(void);  // 04

		// members
		hkArray<hkbCharacter*>      nearbyCharacters;           // 10
		std::int16_t                currentLOD;                 // 20
		std::int16_t                numTracksInLOD;             // 22
		std::uint32_t               pad24;                      // 24
		hkStringPtr                 name;                       // 28
		hkRefPtr<hkbRagdollDriver>  ragdollDriver;              // 30
		hkRefVariant                characterControllerDriver;  // 38
		hkRefVariant                footIkDriver;               // 40
		hkRefVariant                handIkDriver;               // 48
		hkRefPtr<hkbCharacterSetup> setup;                      // 50
		hkRefPtr<hkbBehaviorGraph>  behaviorGraph;              // 58
		hkRefPtr<hkbProjectData>    projectData;                // 60
		hkRefVariant                animationBindingSet;        // 68
		hkRefVariant                raycastInterface;           // 70
		hkRefVariant                world;                      // 78
#ifndef SKYRIM_SUPPORT_AE
		hkbEventQueue* eventQueue;  // 80 - SE 9FB58E frees the queue directly.
#else
		hkRefVariant eventQueue;  // 80
#endif
		hkQsTransform* worldFromModel;        // 88
		hkQsTransform* poseLocal;             // 90 - SE 9FC0C0 allocates numPoseLocal transforms
		std::int32_t   numPoseLocal;          // 98
		bool           deleteWorldFromModel;  // 9C
		bool           deletePoseLocal;       // 9D
		std::uint16_t  pad9E;                 // 9E
	};
	static_assert(offsetof(hkbCharacter, eventQueue) == 0x80);
	static_assert(offsetof(hkbCharacter, worldFromModel) == 0x88);
	static_assert(offsetof(hkbCharacter, poseLocal) == 0x90);
	static_assert(offsetof(hkbCharacter, numPoseLocal) == 0x98);
	static_assert(sizeof(hkbCharacter) == 0xA0);
}
