#pragma once

#include "RE/H/hkContainerAllocators.h"

namespace RE
{
	class hkQsTransform;

	// Opt in only for independent values. In particular, ABI descriptors can be trivially
	// destructible while still carrying a pointer to a resource, or pointing into themselves.
	template <class T>
	inline constexpr bool hkArrayValue = std::is_scalar_v<T> || std::is_same_v<T, hkQsTransform>;

	template <class T>
	concept hkArrayMutableValue = hkArrayValue<T> && std::is_same_v<T, std::remove_cv_t<T>> && std::is_copy_constructible_v<T> &&
	                              std::is_trivially_destructible_v<T> && (alignof(T) <= 16);

	template <class T>
	class hkArrayBase
	{
	public:
		using value_type = T;
		using size_type = std::int32_t;
		using reference = value_type&;
		using const_reference = const value_type&;
		using iterator = T*;
		using const_iterator = const T*;

		reference operator[](size_type a_pos)
		{
			assert(a_pos >= 0 && a_pos < size());
			return data()[a_pos];
		}

		const_reference operator[](size_type a_pos) const
		{
			assert(a_pos >= 0 && a_pos < size());
			return data()[a_pos];
		}

		T* data()
		{
			return _data;
		}

		[[nodiscard]] const T* data() const
		{
			return _data;
		}

		reference front()
		{
			return operator[](0);
		}

		[[nodiscard]] const_reference front() const
		{
			return operator[](0);
		}

		reference back()
		{
			return operator[](size() - 1);
		}

		[[nodiscard]] const_reference back() const
		{
			return operator[](size() - 1);
		}

		iterator begin()
		{
			return empty() ? iterator{} : std::addressof(data()[0]);
		}

		[[nodiscard]] const_iterator begin() const
		{
			return empty() ? const_iterator{} : std::addressof(data()[0]);
		}

		[[nodiscard]] const_iterator cbegin() const
		{
			return begin();
		}

		iterator end()
		{
			return empty() ? iterator{} : data() + size();
		}

		[[nodiscard]] const_iterator end() const
		{
			return empty() ? const_iterator{} : data() + size();
		}

		[[nodiscard]] const_iterator cend() const
		{
			return end();
		}

		[[nodiscard]] bool empty() const
		{
			return size() == 0;
		}

		[[nodiscard]] size_type size() const noexcept
		{
			return _size;
		}

		// Explicit cleanup only. Reading a borrowed array does not confer ownership.
		void ClearAndDeallocate() noexcept
			requires hkArrayMutableValue<T>
		{
			_size = 0;
			ReleaseBuffer();
			_data = nullptr;
			_capacityAndFlags = static_cast<size_type>(kDontDeallocFlag);
		}

		void reserve(size_type a_newCap)
			requires hkArrayMutableValue<T>
		{
			if (a_newCap < 0 || a_newCap > kCapacityMask)
				throw std::bad_array_new_length();
			if (a_newCap <= capacity())
				return;
			if (static_cast<std::size_t>(a_newCap) > (std::numeric_limits<size_type>::max)() / sizeof(T))
				throw std::bad_array_new_length();

			auto*      allocator = hkContainerHeapAllocator::GetSingleton();
			const auto requested = static_cast<size_type>(a_newCap * sizeof(T));
			auto       bytes = requested;
			auto*      buffer = static_cast<T*>(allocator->BufAlloc(bytes));
			if (!buffer)
				throw std::bad_alloc();
			// 9C77DC stores the number of complete elements. SE permits a rounded BufFree size.
			const auto available = bytes / static_cast<size_type>(sizeof(T));
			if (available < a_newCap || available > kCapacityMask) {
				allocator->BufFree(buffer, bytes);
				throw std::bad_array_new_length();
			}
			// hkVector4 has a user-defined copy constructor. The extra capacity stays uninitialized.
			try {
				if (_size)
					std::uninitialized_copy_n(_data, _size, buffer);
			} catch (...) {
				allocator->BufFree(buffer, bytes);
				throw;
			}

			ReleaseBuffer();
			_data = buffer;
			_capacityAndFlags = available;
		}

		[[nodiscard]] size_type capacity() const noexcept
		{
			return _capacityAndFlags & kCapacityMask;
		}

		// Snapshot before reserve. a_value may be an element of this array.
		void push_back(T a_value)
			requires hkArrayMutableValue<T>
		{
			if (_size == capacity()) {
				const auto next = _size == 0 ? 1 : _size + (_size + 1) / 2;
				reserve(next);
			}
			std::construct_at(_data + _size, a_value);
			++_size;
		}

		void resize(size_type a_count)
			requires hkArrayMutableValue<T> && std::is_default_constructible_v<T>
		{
			if (a_count < 0)
				throw std::bad_array_new_length();
			if (a_count > capacity())
				reserve(a_count);
			if (a_count > _size)
				std::uninitialized_value_construct_n(_data + _size, a_count - _size);
			else if (a_count < _size)
				std::destroy_n(_data + a_count, _size - a_count);
			_size = a_count;
		}

		enum : std::uint32_t
		{
			kCapacityMask = 0x3FFFFFFF,
			kFlagMask = 0xC0000000,
			kDontDeallocFlag = (std::uint32_t)1 << 31
		};

	private:
		void ReleaseBuffer() noexcept
		{
			if (_data && (_capacityAndFlags & kDontDeallocFlag) == 0)
				hkContainerHeapAllocator::GetSingleton()->BufFree(_data, static_cast<size_type>(capacity() * sizeof(T)));
		}

	public:
		T*           _data;              // 00
		std::int32_t _size;              // 08
		std::int32_t _capacityAndFlags;  // 0C
	};
	static_assert(sizeof(hkArrayBase<void*>) == 0x10);

	template <class T, class Allocator = void>
	class hkArray : public hkArrayBase<T>
	{
	public:
	};
	static_assert(sizeof(hkArray<void*>) == 0x10);

	template <class T, std::size_t N, class Allocator = void>
	class hkInplaceArray : public hkArray<T, Allocator>
	{
	public:
		T storage[N];  // 10
	};
}
