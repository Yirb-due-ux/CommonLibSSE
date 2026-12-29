#pragma once

#include "RE/H/hkbCharacter.h"

namespace RE
{
	class hkaDefaultAnimationControlMapperData;
	class hkbGeneratorOutputListener;
	class hkbEventQueue;
	class hkbAttachmentManager;

	class hkbContext
	{
	public:
		// members
		hkbCharacter*     character;       // 00
		hkbBehaviorGraph* behavior;        // 08
		hkRefVariant      nodeToIndexMap;  // 10 hkPointerMap<const hkbNode*, int>
		hkbEventQueue*    eventQueue;      // 18
#ifndef SKYRIM_SUPPORT_AE
		// SE 9FE879 copies one pointer from the parent to all character contexts. Its type is unknown.
		void* sharedEventQueue;  // 20
#else
		hkaDefaultAnimationControlMapperData* sharedEventQueue;  // 20
#endif
#ifdef SKYRIM_SUPPORT_AE
		hkRefPtr<hkbGeneratorOutputListener> generatorOutputListener;  // 28
#else
		// SE 9EEE90 initializes a borrowed listener. 9F3A97 dispatches it and AEC6B8 returns without a release.
		hkbGeneratorOutputListener* generatorOutputListener;  // 28
#endif
		bool                  eventTriggeredTransition;  // 30
		std::uint8_t          pad31[7];                  // 31
		hkRefVariant          world;                     // 38
		hkbAttachmentManager* attachmentManager;         // 40
		hkRefVariant          animationCache;            // 48
	};
	static_assert(offsetof(hkbContext, character) == 0x00);
	static_assert(offsetof(hkbContext, sharedEventQueue) == 0x20);
	static_assert(offsetof(hkbContext, generatorOutputListener) == 0x28);
	static_assert(sizeof(hkbContext) == 0x50);
}
