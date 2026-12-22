#include "RE/H/hkStringPtr.h"

namespace RE
{
	hkStringPtr::hkStringPtr(const char* a_data) :
		_data(nullptr)
	{
#ifndef SKYRIM_SUPPORT_AE
		*this = a_data;
#else
		using Assign = hkStringPtr* (*)(hkStringPtr*, const char*);
		static REL::Relocation<Assign> assign{ REL::ID(57231) };  // hkStringPtr::operator=, AE
		assign(this, a_data);
#endif
	}

#ifndef SKYRIM_SUPPORT_AE
	hkStringPtr& hkStringPtr::operator=(const char* a_text)
	{
		using Assign = hkStringPtr* (*)(hkStringPtr*, const char*);
		static REL::Relocation<Assign> assign{ REL::ID(56801) };  // hkStringPtr::operator=, SE 9CB860
																  // SE 9CBA10 frees the old tagged buffer before copying. The input can be
		// a substring of that buffer, so obtain the replacement while it is still alive.
		if (a_text && a_text != data() && (reinterpret_cast<std::uintptr_t>(_data) & kManaged)) {
			hkStringPtr replacement;
			assign(&replacement, a_text);
			assign(this, nullptr);
			_data = std::exchange(replacement._data, nullptr);
		} else {
			assign(this, a_text);
		}
		return *this;
	}

	hkStringPtr hkStringPtr::CloneForNode() const
	{
		if (reinterpret_cast<std::uintptr_t>(_data) & kManaged)
			return hkStringPtr(data());
		return *this;
	}

	void hkStringPtr::Clear() noexcept
	{
		if (reinterpret_cast<std::uintptr_t>(_data) & kManaged)
			*this = nullptr;
		_data = nullptr;
	}
#endif

	const char* hkStringPtr::data() const noexcept
	{
		return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(_data) & ~kManaged);
	}

	const char* hkStringPtr::c_str() const noexcept
	{
		return data();
	}

	bool hkStringPtr::empty() const noexcept
	{
		return !_data || data()[0] == '\0';
	}

	auto hkStringPtr::size() const
		-> size_type
	{
		return _data ? static_cast<size_type>(std::strlen(data())) : 0;
	}

	auto hkStringPtr::length() const
		-> size_type
	{
		return size();
	}
}
