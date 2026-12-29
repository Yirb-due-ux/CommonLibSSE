#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkReferencedObject.h"
#	include "RE/H/hkStringPtr.h"

// Payload layouts for inspecting live behavior events. The engine owns their lifetime.
namespace RE
{
	// SE 1.5.97 C43C0 registers the class.
	class hkbEventPayload : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbEventPayload;

		hkbEventPayload(const hkbEventPayload&) = delete;
		hkbEventPayload& operator=(const hkbEventPayload&) = delete;
		~hkbEventPayload() override;  // 00
	};
	static_assert(sizeof(hkbEventPayload) == 0x10);

	// SE 1.5.97 C76B0 registers members at 1700610.
	class hkbRealEventPayload : public hkbEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbRealEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbRealEventPayload;

		hkbRealEventPayload(const hkbRealEventPayload&) = delete;
		hkbRealEventPayload& operator=(const hkbRealEventPayload&) = delete;
		~hkbRealEventPayload() override;  // 00

		float        data;      // 10
		std::uint8_t pad14[4];  // 14
	};
	static_assert(offsetof(hkbRealEventPayload, data) == 0x10);
	static_assert(sizeof(hkbRealEventPayload) == 0x18);

	// SE 1.5.97 C5E70 registers members at 1701458.
	class hkbIntEventPayload : public hkbEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbIntEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbIntEventPayload;

		hkbIntEventPayload(const hkbIntEventPayload&) = delete;
		hkbIntEventPayload& operator=(const hkbIntEventPayload&) = delete;
		~hkbIntEventPayload() override;  // 00

		std::int32_t data;      // 10
		std::uint8_t pad14[4];  // 14
	};
	static_assert(offsetof(hkbIntEventPayload, data) == 0x10);
	static_assert(sizeof(hkbIntEventPayload) == 0x18);

	// SE 1.5.97 C8BD0 registers members at 17021F8.
	class hkbStringEventPayload : public hkbEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbStringEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbStringEventPayload;

		hkbStringEventPayload(const hkbStringEventPayload&) = delete;
		hkbStringEventPayload& operator=(const hkbStringEventPayload&) = delete;
		~hkbStringEventPayload() override;  // 00

		hkStringPtr data;  // 10
	};
	static_assert(offsetof(hkbStringEventPayload, data) == 0x10);
	static_assert(sizeof(hkbStringEventPayload) == 0x18);

	// SE 1.5.97 C6BE0 registers members at 1702B98.
	class hkbNamedEventPayload : public hkbEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbNamedEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbNamedEventPayload;

		hkbNamedEventPayload(const hkbNamedEventPayload&) = delete;
		hkbNamedEventPayload& operator=(const hkbNamedEventPayload&) = delete;
		~hkbNamedEventPayload() override;  // 00

		hkStringPtr name;  // 10
	};
	static_assert(offsetof(hkbNamedEventPayload, name) == 0x10);
	static_assert(sizeof(hkbNamedEventPayload) == 0x18);

	// SE 1.5.97 C6D80 registers members at 1703338.
	class hkbNamedRealEventPayload : public hkbNamedEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbNamedRealEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbNamedRealEventPayload;

		hkbNamedRealEventPayload(const hkbNamedRealEventPayload&) = delete;
		hkbNamedRealEventPayload& operator=(const hkbNamedRealEventPayload&) = delete;
		~hkbNamedRealEventPayload() override;  // 00

		float        data;      // 18
		std::uint8_t pad1C[4];  // 1C
	};
	static_assert(offsetof(hkbNamedRealEventPayload, data) == 0x18);
	static_assert(sizeof(hkbNamedRealEventPayload) == 0x20);

	// SE 1.5.97 C6CB0 registers members at 1704120.
	class hkbNamedIntEventPayload : public hkbNamedEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbNamedIntEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbNamedIntEventPayload;

		hkbNamedIntEventPayload(const hkbNamedIntEventPayload&) = delete;
		hkbNamedIntEventPayload& operator=(const hkbNamedIntEventPayload&) = delete;
		~hkbNamedIntEventPayload() override;  // 00

		std::int32_t data;      // 18
		std::uint8_t pad1C[4];  // 1C
	};
	static_assert(offsetof(hkbNamedIntEventPayload, data) == 0x18);
	static_assert(sizeof(hkbNamedIntEventPayload) == 0x20);

	// SE 1.5.97 C6E50 registers members at 1704B48.
	class hkbNamedStringEventPayload : public hkbNamedEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbNamedStringEventPayload;
		inline static constexpr auto VTABLE = VTABLE_hkbNamedStringEventPayload;

		hkbNamedStringEventPayload(const hkbNamedStringEventPayload&) = delete;
		hkbNamedStringEventPayload& operator=(const hkbNamedStringEventPayload&) = delete;
		~hkbNamedStringEventPayload() override;  // 00

		hkStringPtr data;  // 18
	};
	static_assert(offsetof(hkbNamedStringEventPayload, data) == 0x18);
	static_assert(sizeof(hkbNamedStringEventPayload) == 0x20);

	// SE 1.5.97 C4420 registers members at 17058C0.
	class hkbEventPayloadList : public hkbEventPayload
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbEventPayloadList;
		inline static constexpr auto VTABLE = VTABLE_hkbEventPayloadList;

		hkbEventPayloadList(const hkbEventPayloadList&) = delete;
		hkbEventPayloadList& operator=(const hkbEventPayloadList&) = delete;
		~hkbEventPayloadList() override;  // 00

		hkArray<hkbEventPayload*> payloads;  // 10
	};
	static_assert(offsetof(hkbEventPayloadList, payloads) == 0x10);
	static_assert(sizeof(hkbEventPayloadList) == 0x20);
}
#endif
