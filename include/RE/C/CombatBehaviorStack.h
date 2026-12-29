#pragma once

#include <cstdint>
#include <type_traits>

namespace RE
{
	class CombatBehaviorStack
	{
	public:
		class ObjectPtr
		{
		public:
			template <typename T>
			T* GetObject()
			{
				return stack ? stack->GetAt<T>(pos) : nullptr;
			}

			template <typename T>
			const T* GetObject() const
			{
				return stack ? stack->GetObject<T>(pos) : nullptr;
			}

			// members
			const CombatBehaviorStack* stack;  // 00
			std::uint32_t              pos;    // 08
			std::uint32_t              pad0C;  // 0C
		};
		static_assert(sizeof(ObjectPtr) == 0x10);

		// The binding may refer to a parent thread. Never cache a buffer address across growth.
		// Use void for raw bytes. A typed view requires a live object with sufficient size and alignment.
		template <typename T>
		T* GetObject(std::uint32_t a_pos)
		{
			return GetAt<T>(a_pos);
		}

		template <typename T>
		const T* GetObject(std::uint32_t a_pos) const
		{
			return GetAt<const T>(a_pos);
		}

		// members
		char*         buffer;      // 00
		std::uint32_t bufferSize;  // 08
		std::uint32_t size;        // 0C

	private:
		// ObjectPtr keeps the stack metadata const. Its own constness controls access to the pointee.
		template <typename T>
		T* GetAt(std::uint32_t a_pos) const
		{
#ifdef SKYRIM_SUPPORT_AE
			return buffer ? reinterpret_cast<T*>(buffer + a_pos) : nullptr;
#else
			if (!buffer || size > bufferSize || a_pos >= size) {
				return nullptr;
			}
			auto address = buffer + a_pos;
			if constexpr (!std::is_void_v<T>) {
				// Native frames are byte packed. A valid offset need not support a typed C++ load.
				if (sizeof(T) > size - a_pos || reinterpret_cast<std::uintptr_t>(address) % alignof(T) != 0) {
					return nullptr;
				}
			}
			return reinterpret_cast<T*>(address);
#endif
		}
	};
	static_assert(sizeof(CombatBehaviorStack) == 0x10);
}
