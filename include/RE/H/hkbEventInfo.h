#pragma once

#ifndef SKYRIM_SUPPORT_AE
namespace RE
{
	// SE reflection 16FEB28 and 1DF7EA8. Event flags have a four-byte stride.
	class hkbEventInfo
	{
	public:
		enum class Flag : std::uint32_t
		{
			kSilent = 1,
			kSyncPoint = 2
		};

		using Flags = REX::EnumSet<Flag, std::uint32_t>;
		Flags flags;  // 00
	};
	static_assert(offsetof(hkbEventInfo, flags) == 0);
	static_assert(sizeof(hkbEventInfo) == 0x04);
}
#endif
