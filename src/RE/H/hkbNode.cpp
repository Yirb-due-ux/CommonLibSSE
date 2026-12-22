#include "RE/H/hkbNode.h"
#include "RE/H/hkbGenerator.h"
#include "RE/H/hkbNodeInfo.h"
#include "RE/H/hkbTransitionEffect.h"

#ifndef SKYRIM_SUPPORT_AE
// SE 1.5.97. Ordinary C++ base destructors own only their layer, never a scalar deleting entry.
namespace RE
{
	hkbBindable::hkbBindable() noexcept :
		cachedBindables{}, areBindablesCached(false)
	{
		cachedBindables._capacityAndFlags = static_cast<std::int32_t>(cachedBindables.kDontDeallocFlag);
	}

	hkbBindable::hkbBindable(const hkbBindable& a_source) noexcept :
		hkbBindable()
	{
		variableBindingSet = a_source.variableBindingSet;
	}

	hkbBindable::~hkbBindable()
	{
		// 9F5AD0. hkRefPtr releases the binding set after the cache, once.
		cachedBindables.ClearAndDeallocate();
	}

	void hkbBindable::CollectBindables(hkbBindableCollector& a_collector)
	{
		a_collector.CollectBindable(this);
	}

	hkbNode::hkbNode() noexcept :
		userData(0), id(0xFFFF), cloneState(CloneState::kDefault)
	{}

	hkbNode::hkbNode(const hkbNode& a_source) noexcept :
		hkbBindable(a_source), userData(0), name(a_source.name.CloneForNode()), id(a_source.id), cloneState(CloneState::kClone)
	{
		// 9FFD90 marks the definition. Re-cloning a live instance must not invalidate its graph identity.
		if (a_source.cloneState.get() == CloneState::kDefault)
			a_source.cloneState = CloneState::kTemplate;
	}

	hkbNode::~hkbNode()
	{
		name.Clear();
	}

	// These SE defaults are literal RETs (9F6130..9F6220), except where noted.
	void hkbNode::Activate(const hkbContext&) {}
	void hkbNode::Update(const hkbContext&, float)
	{
		userData |= 1;  // 9F6240
	}
	void         hkbNode::HandleEvent(const hkbContext&, hkbEvent&) {}
	void         hkbNode::Deactivate(const hkbContext&) {}
	std::int32_t hkbNode::GetMaxNumChildren(GetChildrenFlags)
	{
		return 2;  // 9F61A0
	}
	void hkbNode::GetChildren(GetChildrenFlags, ChildrenInfo&) {}
	bool hkbNode::IsValid(hkStringPtr&) const
	{
		return true;  // 9FFE20
	}
	void     hkbNode::Precompute(const hkbContext&) {}
	hkbNode* hkbNode::CloneNode(hkbBehaviorGraph& a_graph) const
	{
		static REL::Relocation<decltype(&hkbNode::CloneNode)> clone{ REL::ID(57946) };  // hkbNode::CloneNode, SE 9FFE30
		return clone(this, a_graph);
	}
	hkReferencedObject* hkbNode::CreateInternalState()
	{
		return nullptr;  // 9FFF30
	}
	void hkbNode::GetInternalState(hkReferencedObject&) const {}
	void hkbNode::GetInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const {}
	void hkbNode::SetInternalState(const hkReferencedObject&) {}
	void hkbNode::SetInternalStateUser(const hkbContext&, const hkReferencedObject&, hkPointerMap<std::int16_t, const hkbNodeInternalStateInfo*>&) {}
	void hkbNode::GetActiveEvents(hkPointerMap<std::int32_t, bool>&) const {}
	bool hkbNode::IsTransitionEffect() const
	{
		return false;  // 9FFF40
	}
	void hkbNode::GetActiveVariablesSpecial(hkPointerMap<std::int32_t, bool>&) const {}
	bool hkbNode::IsGenerator() const
	{
		return false;  // 9F61F0
	}
	bool hkbNode::IsGraph() const
	{
		return false;  // 9F61D0
	}

	hkbGenerator::~hkbGenerator() = default;
	bool hkbGenerator::IsGenerator() const
	{
		return true;  // 9F61E0
	}
	bool hkbGenerator::CanRecycleOutput() const
	{
		return false;  // A00080
	}
	void hkbGenerator::UpdateSync(const hkbContext&, hkbNodeInfo& a_info)
	{
		// A00090 writes only 12 bytes starting at syncInfo + 40.
		a_info.syncInfo.duration = 0;
		a_info.syncInfo.localTime = 0;
		a_info.syncInfo.playbackSpeed = 1;
	}
	void hkbGenerator::SetLocalTime(float) {}  // A000B0
	void hkbGenerator::StartEcho(float) {}     // 9F6230. Clip overrides consume XMM1.

	hkbTransitionEffect::hkbTransitionEffect() noexcept :
		selfTransitionMode(SelfTransitionMode::kContinueIfCyclicBlendIfAcyclic), eventMode(EventMode::kDefault), defaultEventMode(EventMode::kIgnoreFromGenerator)
	{}
	hkbTransitionEffect::hkbTransitionEffect(const hkbTransitionEffect& a_source) noexcept :
		hkbGenerator(a_source), selfTransitionMode(a_source.selfTransitionMode), eventMode(a_source.eventMode), defaultEventMode(EventMode::kIgnoreFromGenerator)
	{}
	hkbTransitionEffect::~hkbTransitionEffect() = default;
	bool hkbTransitionEffect::IsTransitionEffect() const
	{
		return true;  // A24270
	}
}
#endif
