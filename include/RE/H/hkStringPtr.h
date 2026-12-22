#pragma once

namespace RE
{
	class hkStringPtr
	{
	public:
		hkStringPtr() noexcept : _data(nullptr) {}
		hkStringPtr(const char* a_data);
#ifndef SKYRIM_SUPPORT_AE
		// Keep the ABI wrapper trivially destructible. Assign text, never another object's ownership bit.

		hkStringPtr& operator=(const hkStringPtr&) = delete;
		hkStringPtr& operator=(const char* a_text);

	private:
		friend class hkbNode;
		// Only CloneForNode can copy an untagged view. A tagged value must be duplicated.
		hkStringPtr(const hkStringPtr&) noexcept = default;
		[[nodiscard]] hkStringPtr CloneForNode() const;
		void                      Clear() noexcept;
#endif

	public:
		// member types
		using size_type = std::int32_t;

		// members access
		[[nodiscard]] const char* data() const noexcept;
		[[nodiscard]] const char* c_str() const noexcept;

		// capacity
		[[nodiscard]] bool      empty() const noexcept;
		[[nodiscard]] size_type size() const;
		[[nodiscard]] size_type length() const;

	protected:
		enum
		{
			kManaged = 1 << 0
		};

		const char* _data;  // 0
	};
	static_assert(sizeof(hkStringPtr) == 0x8);
}
