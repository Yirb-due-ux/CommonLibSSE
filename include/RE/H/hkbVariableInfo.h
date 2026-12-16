#pragma once
#include <cstddef>
#include <cstdint>

// SE 1.5.97 reflection 1DF74B0/1DF74D8 and 1DFB4A0/1DFB4C8. A45BFF reads type at index * 6 + 4.
namespace RE
{
	struct hkbRoleAttribute
	{
		std::int16_t role;
		std::int16_t flags;
	};
	static_assert(offsetof(hkbRoleAttribute, flags) == 2);
	static_assert(sizeof(hkbRoleAttribute) == 4);

	class hkbVariableInfo
	{
	public:
		enum class VariableType : std::int8_t
		{
			// SE 1.5.97 reflection enum at 1706E60, stride 0x10.
			kBool = 0,
			kInt8 = 1,
			kInt16 = 2,
			kInt32 = 3,
			kReal = 4,
			kPointer = 5,
			kVector3 = 6,
			kVector4 = 7,
			kQuaternion = 8
		};

		hkbRoleAttribute role;
		VariableType     type;
	};
	static_assert(offsetof(hkbVariableInfo, type) == 4);
	static_assert(sizeof(hkbVariableInfo) == 6);
}
