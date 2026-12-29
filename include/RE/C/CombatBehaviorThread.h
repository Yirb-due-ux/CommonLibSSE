#pragma once

#include "RE/B/BSTArray.h"
#include "RE/B/BSTTuple.h"
#include "RE/C/CombatBehaviorStack.h"

namespace RE
{
	class CombatBehaviorController;
	class CombatBehaviorTreeNode;

	class CombatBehaviorThread
	{
	public:
		enum class Status
		{
			kNormal = 0,
#ifdef SKYRIM_SUPPORT_AE
			kAdditiveDeprecated = 1,
			kAdditive = 2
#else
			kFailed = 1,
			kAborted = 2,
			// Keep the old numeric aliases for source compatibility.
			kAdditiveDeprecated = kFailed,
			kAdditive = kAborted
#endif
		};

		enum class State
		{
			kAscending = 0,
			kUpdating = 1,
			kDescending = 2,
			kRestarting = 3
		};

		enum class Flag
		{
			kPaused = 1 << 0,
			kSuspended = 1 << 1,
			kUnk2 = 1 << 2,
			kIsWorking_mb = 1 << 3
		};

#ifndef SKYRIM_SUPPORT_AE
		[[nodiscard]] bool GetInitialUpdate() const
		{
			using func_t = decltype(&CombatBehaviorThread::GetInitialUpdate);
			static REL::Relocation<func_t> func{ REL::ID(46232) };  // CombatBehaviorThread::GetInitialUpdate, SE 0x7C6A70
			return func(this);
		}

		[[nodiscard]] bool GetAscendingUpdate() const
		{
			using func_t = decltype(&CombatBehaviorThread::GetAscendingUpdate);
			static REL::Relocation<func_t> func{ REL::ID(46233) };  // CombatBehaviorThread::GetAscendingUpdate, SE 0x7C6AA0
			return func(this);
		}

		// Index in the parent thread's children. Returns UINT32_MAX when absent.
		[[nodiscard]] std::uint32_t GetChildIndex() const
		{
			using func_t = decltype(&CombatBehaviorThread::GetChildIndex);
			static REL::Relocation<func_t> func{ REL::ID(46531) };  // CombatBehaviorThread::GetChildIndex, SE 0x7D0790
			return func(this);
		}

		// The top frame survives until Exit returns, even after currentNode changes.
		// The active context can live on a different thread's stack.
		template <typename T>
		[[nodiscard]] T* GetCurrentStackObject()
		{
			return stackFrame.empty() ? nullptr : stack.GetObject<T>(stackPos);
		}

		template <typename T>
		[[nodiscard]] const T* GetCurrentStackObject() const
		{
			return stackFrame.empty() ? nullptr : stack.GetObject<T>(stackPos);
		}
#endif

		template <typename T>
		T* GetCurrentObject()
		{
			return currentContextPtr.GetObject<T>();
		}

		template <typename T>
		const T* GetCurrentObject() const
		{
			return currentContextPtr.GetObject<T>();
		}

		// members
		CombatBehaviorStack                                                       stack;              // 000
		BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, std::uint32_t>, 16> stackFrame;         // 010
		std::uint32_t                                                             stackPos;           // 120
		std::uint32_t                                                             pad124;             // 124
		CombatBehaviorStack::ObjectPtr                                            currentContextPtr;  // 128
		const CombatBehaviorTreeNode*                                             currentNode;        // 138
		const CombatBehaviorTreeNode*                                             previousNode;       // 140
		REX::EnumSet<Status, std::int32_t>                                        status;             // 148
		REX::EnumSet<State, std::int32_t>                                         state;              // 14C
		REX::EnumSet<Flag, std::int32_t>                                          flags;              // 150
		std::uint32_t                                                             threadID;           // 154
		CombatBehaviorController*                                                 controller;         // 158
		CombatBehaviorThread*                                                     parent;             // 160
		BSTSmallArray<CombatBehaviorThread*, 4>                                   children;           // 168
	};
#ifndef SKYRIM_SUPPORT_AE
	static_assert(offsetof(CombatBehaviorThread, stackPos) == 0x120);
	static_assert(offsetof(CombatBehaviorThread, currentContextPtr) == 0x128);
	static_assert(offsetof(CombatBehaviorThread, currentNode) == 0x138);
	static_assert(offsetof(CombatBehaviorThread, previousNode) == 0x140);
	static_assert(offsetof(CombatBehaviorThread, status) == 0x148);
	static_assert(offsetof(CombatBehaviorThread, state) == 0x14C);
	static_assert(offsetof(CombatBehaviorThread, controller) == 0x158);
	static_assert(offsetof(CombatBehaviorThread, children) == 0x168);
#endif
	static_assert(sizeof(CombatBehaviorThread) == 0x198);
}
