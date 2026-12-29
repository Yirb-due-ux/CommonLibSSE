#pragma once

namespace RE
{
	class NiAnimationKey
	{
	public:
		enum class KeyContent
		{
			kFloat,
			kPos,
			kRot,
			kColor,
			kText,
			kBool,

			kTotal
		};

		enum class KeyType
		{
			kNoInterp,
			kLink,
#ifndef SKYRIM_SUPPORT_AE
			kLin = kLink,
#endif
			kBez,
			kTCB,
			kEuler,
			kStrip,
#ifndef SKYRIM_SUPPORT_AE
			kStep = kStrip,
#endif

			kTotal
		};

#ifndef SKYRIM_SUPPORT_AE
		// SE 3014A80, populated at startup. A zero denotes an unregistered pair.
		[[nodiscard]] static constexpr std::uint8_t GetKeySize(KeyContent a_content, KeyType a_type) noexcept
		{
			constexpr std::uint8_t sizes[][6]{
				// None, linear, Bezier, TCB, Euler, step
				{ 0x08, 0x08, 0x10, 0x1C, 0, 0x08 },     // Float
				{ 0x10, 0x10, 0x40, 0x4C, 0, 0x10 },     // Position
				{ 0x14, 0x14, 0x24, 0x40, 0x58, 0x14 },  // Rotation
				{ 0x14, 0x14, 0, 0, 0, 0x14 },           // Color
				{},                                      // Text
				{ 0x08, 0, 0, 0, 0, 0x08 }               // Boolean
			};

			const auto row = static_cast<std::size_t>(a_content);
			const auto column = static_cast<std::size_t>(a_type);
			if (row >= std::size(sizes) || column >= std::size(sizes[0])) {
				return 0;
			}
			return sizes[row][column];
		}

		// The caller owns the array. A key's base class is smaller than most strides.
		[[nodiscard]] static const NiAnimationKey* FindKey(
			const void* a_keys, std::uint32_t a_count, std::uint32_t a_index,
			KeyContent a_content, KeyType a_type, std::uint8_t a_stride) noexcept
		{
			if (!a_keys || a_index >= a_count) {
				return nullptr;
			}
			if (!a_stride || a_stride != GetKeySize(a_content, a_type)) {
				return nullptr;
			}

			const auto offset = static_cast<std::size_t>(a_index) * a_stride;
			return reinterpret_cast<const NiAnimationKey*>(static_cast<const std::byte*>(a_keys) + offset);
		}
#endif

		NiAnimationKey();
		NiAnimationKey(float a_time);
		~NiAnimationKey();

		[[nodiscard]] float           GetTime() const;
		void                          SetTime(float a_time);
		[[nodiscard]] NiAnimationKey* GetKeyAt(std::uint32_t a_index, std::uint8_t a_keySize) const;

	protected:
		// members
		float _time;  // 00
	};
	static_assert(sizeof(NiAnimationKey) == 0x4);
}
