#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "REL/ID.h"

namespace RE
{
	// Borrowed prefix of the SE feedback visitor, produced at 0x7315DD and read at 0x731D12.
	struct BSFootIkFeedback
	{
		inline static constexpr REL::ID VisitID{ 42530 };  // Visit active graph, SE 0x731BD0

		BSFootIkFeedback() = delete;
		BSFootIkFeedback(const BSFootIkFeedback&) = delete;
		BSFootIkFeedback& operator=(const BSFootIkFeedback&) = delete;
		std::byte         unk00[0x23];
		bool              onStairs;
	};
	static_assert(offsetof(BSFootIkFeedback, onStairs) == 0x23);
}
#endif
