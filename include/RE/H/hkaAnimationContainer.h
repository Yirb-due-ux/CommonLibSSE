#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkReferencedObject.h"

// Animation assets grouped by the Havok loader. Pointers are for inspection only.
namespace RE
{
	class hkaAnimation;
	class hkaAnimationBinding;
	class hkaBoneAttachment;
	class hkaMeshBinding;
	class hkaSkeleton;

	// SE 1.5.97 D37C0 registers members at 1744680.
	class hkaAnimationContainer : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkaAnimationContainer;
		inline static constexpr auto VTABLE = VTABLE_hkaAnimationContainer;

		hkaAnimationContainer(const hkaAnimationContainer&) = delete;
		hkaAnimationContainer& operator=(const hkaAnimationContainer&) = delete;
		~hkaAnimationContainer() override;  // 00

		hkArray<hkaSkeleton*>         skeletons;    // 10
		hkArray<hkaAnimation*>        animations;   // 20
		hkArray<hkaAnimationBinding*> bindings;     // 30
		hkArray<hkaBoneAttachment*>   attachments;  // 40
		hkArray<hkaMeshBinding*>      skins;        // 50
	};
	static_assert(offsetof(hkaAnimationContainer, skeletons) == 0x10);
	static_assert(offsetof(hkaAnimationContainer, animations) == 0x20);
	static_assert(offsetof(hkaAnimationContainer, bindings) == 0x30);
	static_assert(offsetof(hkaAnimationContainer, attachments) == 0x40);
	static_assert(offsetof(hkaAnimationContainer, skins) == 0x50);
	static_assert(sizeof(hkaAnimationContainer) == 0x60);
}
#endif
