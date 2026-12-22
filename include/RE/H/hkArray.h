#pragma once

#include "RE/H/hkContainerAllocators.h"

namespace RE
{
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
			return empty() ? iterator{} : std::addressof(data()[size()]);
		}

		[[nodiscard]] const_iterator end() const
		{
			return empty() ? const_iterator{} : std::addressof(data()[size()]);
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

		// For owning arrays of plain records only. SE 9F5AD0 and A05EB0 use capacity, never live count.
		void ClearAndDeallocate() noexcept
			requires std::is_trivially_destructible_v<T>
		{
			_size = 0;
			if ((_capacityAndFlags & kDontDeallocFlag) == 0 && _data) {
				auto* allocator = hkContainerHeapAllocator::GetSingleton();
				allocator->BufFree(_data, static_cast<std::int32_t>(capacity() * sizeof(T)));
			}
			_data = nullptr;
			_capacityAndFlags = static_cast<std::int32_t>(kDontDeallocFlag);
		}

		void reserve(size_type a_newCap)
		{
			assert(a_newCap <= kCapacityMask);
			if (a_newCap <= capacity()) {
				return;
			}

			auto allocator = hkContainerHeapAllocator::GetSingleton();
			if (static_cast<std::size_t>(a_newCap) > (std::numeric_limits<size_type>::max)() / sizeof(T))
				throw std::bad_array_new_length();
			size_type newSize = static_cast<size_type>(a_newCap * sizeof(T));
			T*        newMem = static_cast<T*>(allocator->BufAlloc(newSize));
			if (!newMem)
				throw std::bad_alloc();
			std::memset(newMem, 0, newSize);
			if (_data) {
				size_type oldSize = size() * sizeof(T);
				std::memcpy(newMem, _data, oldSize);
				if ((_capacityAndFlags & kDontDeallocFlag) == 0) {
					allocator->BufFree(_data, static_cast<size_type>(capacity() * sizeof(T)));
				}
			}

			_data = newMem;
			_capacityAndFlags = static_cast<size_type>(newSize / sizeof(T));
		}

		[[nodiscard]] size_type capacity() const noexcept
		{
			return _capacityAndFlags & kCapacityMask;
		}

		void push_back(const T& a_value)
		{
			if (size() == capacity()) {
				reserve(size() == 0 ? 1 : static_cast<size_type>(std::ceil(size() * GROWTH_FACTOR)));
			}
			_data[_size++] = a_value;
		}

		void resize(size_type a_count)
		{
			assert(a_count >= 0 && a_count <= kCapacityMask);
			if (a_count > capacity())
				reserve(a_count);
			while (_size > a_count)
				std::destroy_at(_data + --_size);
			while (_size < a_count) {
				std::construct_at(_data + _size);
				++_size;
			}
		}

		enum : std::uint32_t
		{
			kCapacityMask = 0x3FFFFFFF,
			kFlagMask = 0xC0000000,
			kDontDeallocFlag = (std::uint32_t)1 << 31
		};

		static constexpr float GROWTH_FACTOR = 1.5;  // NOT PART OF NATIVE TYPE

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
