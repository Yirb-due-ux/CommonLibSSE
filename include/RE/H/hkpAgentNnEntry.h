#pragma once

namespace RE
{
	class hkpLinkedCollidable;
	class hkpSimpleConstraintContactMgr;

#ifndef SKYRIM_SUPPORT_AE
	// Only the prefix borrowed by a collision callback is exposed. Do not allocate or index these by size.
	struct hkpAgentNnEntry
	{
		hkpAgentNnEntry() = delete;
		hkpAgentNnEntry(const hkpAgentNnEntry&) = delete;
		hkpAgentNnEntry&               operator=(const hkpAgentNnEntry&) = delete;
		std::uint64_t                  header;          // 00
		hkpSimpleConstraintContactMgr* contactManager;  // 08 - check concrete table before use
		std::uint64_t                  unk10;           // 10
		hkpLinkedCollidable*           collidables[2];  // 18 - SE DF16F3 and DF16F7
	};
	static_assert(offsetof(hkpAgentNnEntry, contactManager) == 0x08);
	static_assert(offsetof(hkpAgentNnEntry, collidables) == 0x18);
#endif
}
