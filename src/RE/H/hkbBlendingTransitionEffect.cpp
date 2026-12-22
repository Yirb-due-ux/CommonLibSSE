#include "RE/H/hkbBlendingTransitionEffect.h"
#include "RE/H/hkMemoryAllocator.h"
#include "RE/H/hkMemoryRouter.h"
#include "RE/H/hkbBehaviorGraph.h"

#ifndef SKYRIM_SUPPORT_AE
// SE 1.5.97 qualified base calls. Native routines can dispatch again on the complete derived object.
namespace RE
{
	using BlendingEffect = hkbBlendingTransitionEffect;

	hkbBlendingTransitionEffect::hkbBlendingTransitionEffect() noexcept :
		duration(0), toGeneratorStartTimeFraction(0), flags(FlagBits::kNone),
		endMode(EndMode::kNone), blendCurve(hkbBlendCurveUtils::BlendCurve::kSmooth),
		fromGenerator(nullptr), toGenerator(nullptr), characterPoseAtBeginningOfTransition{},
		timeRemaining(0), timeInTransition(0), applySelfTransition(false), initializeCharacterPose(false)
	{
		auto& pose = characterPoseAtBeginningOfTransition;
		pose._capacityAndFlags = static_cast<std::int32_t>(pose.kDontDeallocFlag);
	}

	// A3F690 copies the definition only. Endpoints, pose storage and clocks are per instance.
	hkbBlendingTransitionEffect::hkbBlendingTransitionEffect(const BlendingEffect& a_source) noexcept :
		hkbTransitionEffect(a_source), duration(a_source.duration), toGeneratorStartTimeFraction(a_source.toGeneratorStartTimeFraction),
		flags(a_source.flags), endMode(a_source.endMode), blendCurve(a_source.blendCurve),
		fromGenerator(nullptr), toGenerator(nullptr), characterPoseAtBeginningOfTransition{},
		timeRemaining(0), timeInTransition(0), applySelfTransition(false), initializeCharacterPose(false)
	{
		auto& pose = characterPoseAtBeginningOfTransition;
		pose._capacityAndFlags = static_cast<std::int32_t>(pose.kDontDeallocFlag);
	}

	hkbBlendingTransitionEffect::~hkbBlendingTransitionEffect()
	{
		characterPoseAtBeginningOfTransition.ClearAndDeallocate();
	}

	void* BlendingEffect::AllocateClone(std::size_t a_size) noexcept
	{
		auto* router = hkMemoryRouter::GetInstancePtr();
		if (!router || !router->Heap)
			return nullptr;
		return router->Heap->BlockAlloc(static_cast<std::int32_t>(a_size));
	}

	void BlendingEffect::operator delete(void* a_object, std::size_t a_size) noexcept
	{
		// MSVC's deleting destructor supplies sizeof(the complete type), including any derived tail.
		hkMemoryRouter::GetInstance().Heap->BlockFree(a_object, static_cast<std::int32_t>(a_size));
	}

	const hkClass* BlendingEffect::GetClassType() const
	{
		static REL::Relocation<decltype(&BlendingEffect::GetClassType)> get{ REL::ID(59275) };  // GetClassType, SE A3F7A0
		return get(this);
	}

	void BlendingEffect::Activate(const hkbContext& a_context)
	{
		static REL::Relocation<decltype(&BlendingEffect::Activate)> activate{ REL::ID(59276) };  // Activate, SE A3F7B0
		activate(this, a_context);
	}
	void BlendingEffect::Update(const hkbContext& a_context, float a_timestep)
	{
		static REL::Relocation<decltype(&BlendingEffect::Update)> update{ REL::ID(59277) };  // Update, SE A3F820
		update(this, a_context, a_timestep);
	}
	void BlendingEffect::Deactivate(const hkbContext& a_context)
	{
		static REL::Relocation<decltype(&BlendingEffect::Deactivate)> deactivate{ REL::ID(59278) };  // Deactivate, SE A3F830
		deactivate(this, a_context);
	}
	void BlendingEffect::GetChildren(GetChildrenFlags a_flags, ChildrenInfo& a_children)
	{
		static REL::Relocation<decltype(&BlendingEffect::GetChildren)> children{ REL::ID(59279) };  // GetChildren, SE A3F850
		children(this, a_flags, a_children);
	}
	hkbNode* BlendingEffect::CloneNode(hkbBehaviorGraph& a_graph) const
	{
		static REL::Relocation<decltype(&BlendingEffect::CloneNode)> clone{ REL::ID(59280) };  // CloneNode, SE A3F9D0
		return clone(this, a_graph);
	}
	hkReferencedObject* BlendingEffect::CreateInternalState()
	{
		static REL::Relocation<decltype(&BlendingEffect::CreateInternalState)> create{ REL::ID(59299) };  // CreateInternalState, SE A404F0
		return create(this);
	}
	void BlendingEffect::GetInternalState(hkReferencedObject& a_state) const
	{
		static REL::Relocation<decltype(&BlendingEffect::GetInternalState)> read{ REL::ID(59300) };  // GetInternalState, SE A40540
		read(this, a_state);
	}
	void BlendingEffect::SetInternalState(const hkReferencedObject& a_state)
	{
		static REL::Relocation<decltype(&BlendingEffect::SetInternalState)> write{ REL::ID(59301) };  // SetInternalState, SE A40640
		write(this, a_state);
	}
	void BlendingEffect::Generate(const hkbContext& a_context, const hkbGeneratorOutput** a_children, hkbGeneratorOutput& a_output, float a_timeOffset) const
	{
		static REL::Relocation<decltype(&BlendingEffect::Generate)> generate{ REL::ID(59281) };  // Generate, SE A3FA20
		generate(this, a_context, a_children, a_output, a_timeOffset);
	}
	bool BlendingEffect::CanRecycleOutput() const
	{
		return fromGenerator == toGenerator;  // A3FA70
	}
	void BlendingEffect::UpdateSync(const hkbContext& a_context, hkbNodeInfo& a_info)
	{
		static REL::Relocation<decltype(&BlendingEffect::UpdateSync)> sync{ REL::ID(59283) };  // UpdateSync, SE A3FA90
		sync(this, a_context, a_info);
	}
	bool BlendingEffect::IsDone()
	{
		static REL::Relocation<decltype(&BlendingEffect::IsDone)> done{ REL::ID(59284) };  // IsDone, SE A3FAA0
		return done(this);
	}
	void BlendingEffect::SetFromGenerator(hkbGenerator* a_source)
	{
		fromGenerator = a_source;  // A3FAD0
	}
	void BlendingEffect::SetToGenerator(hkbGenerator* a_target)
	{
		toGenerator = a_target;  // A3FAE0
	}
	float BlendingEffect::GetFromGeneratorBlendOutTime()
	{
		return duration;  // A3FAF0
	}
	float BlendingEffect::GetToGeneratorBlendInTime()
	{
		return duration;  // A3FB00
	}
	bool BlendingEffect::IsSyncable(hkbBehaviorGraph& a_graph)
	{
		static REL::Relocation<decltype(&BlendingEffect::IsSyncable)> syncable{ REL::ID(59292) };  // IsSyncable, SE A40260
		return syncable(this, a_graph);
	}
	bool BlendingEffect::HasToGeneratorBeenActivatedInThisFrame() const
	{
		static REL::Relocation<decltype(&BlendingEffect::HasToGeneratorBeenActivatedInThisFrame)> started{ REL::ID(59293) };  // HasToGeneratorBeenActivatedInThisFrame, SE A40360
		return started(this);
	}
	bool BlendingEffect::UseFromGeneratorToSyncOnly() const
	{
		return false;  // A40380
	}
	const hkbGeneratorSyncInfo& BlendingEffect::GetFromGeneratorSyncInfo(hkbBehaviorGraph& a_graph)
	{
		static REL::Relocation<decltype(&BlendingEffect::GetFromGeneratorSyncInfo)> source{ REL::ID(59295) };  // GetFromGeneratorSyncInfo, SE A40390
		return source(this, a_graph);
	}
	float BlendingEffect::GetTransitionDuration() const
	{
		return duration;  // A40410
	}
	bool BlendingEffect::IsFirstFrame() const
	{
		return HasToGeneratorBeenActivatedInThisFrame();  // A40420 tail-dispatches slot 22.
	}
}
#endif
