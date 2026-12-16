#pragma once
#include "RE/A/AnimationFileManagerSingleton.h"
#include "RE/B/BShkbAnimationGraph.h"
#include "RE/H/hkbAnimationBindingSet.h"
#include "RE/H/hkbClipGenerator.h"

// SE 1.5.97 B06720 creates one 0x28 slot per animation. B01980 replaces its binding under AEB360.
namespace RE
{
	class hkbAnimationBindingWithTriggers : public hkReferencedObject
	{
	public:
		hkaAnimationBinding*   binding;
		hkArray<hkClipTrigger> triggers;
	};
	static_assert(offsetof(hkbAnimationBindingWithTriggers, binding) == 0x10);
	static_assert(offsetof(hkbAnimationBindingWithTriggers, triggers) == 0x18);
	static_assert(sizeof(hkbAnimationBindingWithTriggers) == 0x28);
}

// These are the same file operations called by Queue (B09FB0), Load (B0A150) and Unload (B0A2C0).
namespace RE::AnimationFiles
{
	using Manager = AnimationFileManagerSingleton;
	using Key = Manager::AnimationFileInfo;
	using Resolve = bool (*)(Manager*, const hkbContext&, std::int16_t, BSSynchronizedClipGenerator*, Key*, std::uint32_t*);
	using Enqueue = std::int32_t (*)(Manager*, const Key*);
	using Cancel = void (*)(Manager*, const Key*);
	using Update = void (*)(Manager*);

	struct Functions
	{
		REL::Relocation<Resolve> resolve{ REL::ID(63075) };  // resolve project animation, SE 0xB0A5C0
		REL::Relocation<Enqueue> enqueue{ REL::ID(63076) };  // enqueue file, SE 0xB0A820
		REL::Relocation<Cancel>  cancel{ REL::ID(63077) };   // drop pending file reference, SE 0xB0A9C0
		REL::Relocation<Update>  update{ REL::ID(63080) };   // advance file requests, SE 0xB0ACD0
	};

	// AF0D10 returns the key at the start of the project's entry or a zero key.
	inline const Key* GetKey(const BShkbAnimationGraph* a_graph, std::int16_t a_index)
	{
		static REL::Relocation<decltype(&GetKey)> get{ REL::ID(62655) };  // GetHashedAnimFromAnimIndex, SE 0xAF0D10
		return get(a_graph, a_index);
	}

	inline void Release(Manager& a_manager, const hkbContext& a_context, std::int16_t a_index)
	{
		// Vtable 282545 slot 5 passes a null file to AEB360 and releases the displaced resource.
		a_manager.Unk_05(a_context, a_index);
	}
	static_assert(offsetof(Manager, lockB) == 0x14);
	static_assert(offsetof(Manager, currentAnimation) == 0x20);
	static_assert(offsetof(Manager, queuedAnimations) == 0x38);
	static_assert(offsetof(Manager, loadedAnimations) == 0x50);
	static_assert(offsetof(hkbCharacter, animationBindingSet) == 0x68);
	static_assert(offsetof(BShkbAnimationGraph, projectDBData) == 0x200);
	static_assert(sizeof(Key) == 0xc);
}
