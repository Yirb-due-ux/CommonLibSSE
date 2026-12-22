#include "RE/H/hkStringPtr.h"

namespace RE
{
	hkStringPtr::hkStringPtr(const char* a_data) :
		_data(nullptr)
	{
		using func_t = std::add_pointer_t<hkStringPtr*(hkStringPtr&, const char*)>;
		static REL::Relocation<func_t> func{ RELOCATION_ID(56801, 57231) };  // hkStringPtr::operator=, SE 9CB860
		func(*this, a_data);
	}

#ifndef SKYRIM_SUPPORT_AE
	hkStringPtr hkStringPtr::CloneForNode() const
	{
		if (reinterpret_cast<std::uintptr_t>(_data) & kManaged)
			return hkStringPtr(data());
		return *this;
	}

	void hkStringPtr::Clear() noexcept
	{
		if (reinterpret_cast<std::uintptr_t>(_data) & kManaged) {
			using Assign = hkStringPtr* (*)(hkStringPtr*, const char*);
			static REL::Relocation<Assign> assign{ REL::ID(56801) };  // hkStringPtr::operator=, SE 9CB860
			assign(this, nullptr);
		}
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
