#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/A/AITimer.h"
#	include "RE/B/BSFixedString.h"
#	include "RE/B/BSPointerHandle.h"
#	include "RE/C/CombatObject.h"
#	include "RE/N/NiAVObject.h"
#	include "RE/N/NiPoint3.h"
#	include "RE/N/NiSmartPointer.h"

namespace RE
{
	// SE combat actions own their aim controllers. The CombatController registry only borrows them.
	class BGSLoadFormBuffer;
	class BGSProjectile;
	class CombatController;

	class CombatAimControllerBase : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAimControllerBase;
		inline static constexpr auto VTABLE = VTABLE_CombatAimControllerBase;

		CombatAimControllerBase() = delete;
		CombatAimControllerBase(const CombatAimControllerBase&) = delete;
		CombatAimControllerBase& operator=(const CombatAimControllerBase&) = delete;

		~CombatAimControllerBase() override;  // 00
	};
	static_assert(sizeof(CombatAimControllerBase) == 0x10);

	class CombatAimController : public CombatAimControllerBase
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAimController;
		inline static constexpr auto VTABLE = VTABLE_CombatAimController;

		enum class Flag : std::uint32_t
		{
			kHasAim = 1u << 0,
			kExcludedFromSelection = 1u << 1,  // Also skips automatic updates and source lookup.
			kSuppressSecondaryAim = 1u << 4,   // Suppresses the owner's secondary aim request.
			kPriorityBoost = 1u << 6,
			kKeepPriorityBoost = 1u << 10,
			kUseAimForLOS = 1u << 11
		};

		~CombatAimController() override;                            // 00
		std::uint32_t GetObjectType() override;                     // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04

		// These checks may refresh aim. Use only during combat updates with a live owner and actors.
		[[nodiscard]] virtual bool CheckAimBetween(const NiPoint3& a_from, const NiPoint3& a_to);  // 05
		[[nodiscard]] virtual bool CheckAimFrom(const NiPoint3& a_from);                           // 06
		[[nodiscard]] virtual bool CheckAimCone(float a_fullAngleDegrees);                         // 07
		virtual void               Update();                                                       // 08

	protected:
		// Clones start with zero references and try to register if an owner exists.
		// The owning action must retain and prepare the clone.
		[[nodiscard]] virtual CombatAimController* Clone() const;                             // 09
		virtual void                               FinishLoadGame(BGSLoadFormBuffer* a_buf);  // 0A

	public:
		[[nodiscard]] std::uint32_t CalculatePriority(std::int32_t a_priority) const
		{
			using func_t = decltype(&CombatAimController::CalculatePriority);
			static REL::Relocation<func_t> func{ REL::ID(43137) };  // CombatAimController::CalculatePriority, SE 0x75AD70
			return func(this, a_priority);
		}

		// Keep the last position and update timer. Selection is recomputed by the owner.
		void ClearAim() noexcept
		{
			flags.reset(Flag::kHasAim);  // SE 0x75AD60
		}

		void SetAim(const NiPoint3& a_position)
		{
			using func_t = decltype(&CombatAimController::SetAim);
			static REL::Relocation<func_t> func{ REL::ID(43135) };  // CombatAimController::SetAim, SE 0x75AD30
			func(this, a_position);
		}

		// Queries for a different target may refresh detection. The current target uses combat state.
		[[nodiscard]] bool HasTargetLOS() const
		{
			using func_t = decltype(&CombatAimController::HasTargetLOS);
			static REL::Relocation<func_t> func{ REL::ID(43139) };  // CombatAimController::HasTargetLOS, SE 0x75ADE0
			return func(this);
		}

		// Checks whether tracking can use the live position. Other targets require detection LOS.
		[[nodiscard]] bool CanUseCurrentTargetPosition() const
		{
			using func_t = decltype(&CombatAimController::CanUseCurrentTargetPosition);
			static REL::Relocation<func_t> func{ REL::ID(43140) };  // CombatAimController::CanUseCurrentTargetPosition, SE 0x75B010
			return func(this);
		}

		// Leaves the output unchanged when no recent sighting is available.
		[[nodiscard]] bool GetTargetLastSeenLocation(NiPoint3& a_location) const
		{
			using func_t = decltype(&CombatAimController::GetTargetLastSeenLocation);
			static REL::Relocation<func_t> func{ REL::ID(43141) };  // CombatAimController::GetTargetLastSeenLocation, SE 0x75B240
			return func(this, a_location);
		}

		// members
		const void*                       source;             // 10 - borrowed identity, including a weapon or caster
		NiPoint3                          aimLocation;        // 18
		std::uint32_t                     unk24;              // 24
		CombatController*                 controller;         // 28 - borrowed, cleared on load and owner teardown
		ActorHandle                       target;             // 30 - zero falls back to the controller's target
		std::int32_t                      priority;           // 34
		std::int32_t                      secondaryPriority;  // 38
		REX::EnumSet<Flag, std::uint32_t> flags;              // 3C
		AITimer                           updateTimer;        // 40
	};
	static_assert(offsetof(CombatAimController, source) == 0x10);
	static_assert(offsetof(CombatAimController, aimLocation) == 0x18);
	static_assert(offsetof(CombatAimController, controller) == 0x28);
	static_assert(offsetof(CombatAimController, target) == 0x30);
	static_assert(offsetof(CombatAimController, priority) == 0x34);
	static_assert(offsetof(CombatAimController, secondaryPriority) == 0x38);
	static_assert(offsetof(CombatAimController, flags) == 0x3C);
	static_assert(offsetof(CombatAimController, updateTimer) == 0x40);
	static_assert(sizeof(CombatAimController) == 0x48);

	class CombatTrackTargetAimController : public CombatAimController
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatTrackTargetAimController;
		inline static constexpr auto VTABLE = VTABLE_CombatTrackTargetAimController;

		~CombatTrackTargetAimController() override;                 // 00
		std::uint32_t GetObjectType() override;                     // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04
		void          Update() override;                            // 08

	protected:
		CombatAimController* Clone() const override;  // 09

	public:
		// members
		float        maxTrackingDistance;  // 48 - add actor extents, FLT_MAX bypasses the distance test
		bool         useLastSeenLocation;  // 4C - when already aiming and LOS is lost
		std::uint8_t pad4D[3];             // 4D
	};
	static_assert(offsetof(CombatTrackTargetAimController, maxTrackingDistance) == 0x48);
	static_assert(offsetof(CombatTrackTargetAimController, useLastSeenLocation) == 0x4C);
	static_assert(sizeof(CombatTrackTargetAimController) == 0x50);

	class CombatMeleeAimController : public CombatTrackTargetAimController
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatMeleeAimController;
		inline static constexpr auto VTABLE = VTABLE_CombatMeleeAimController;

		~CombatMeleeAimController() override;                                                  // 00
		std::uint32_t GetObjectType() override;                                                // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;                             // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;                             // 04
		bool          CheckAimBetween(const NiPoint3& a_from, const NiPoint3& a_to) override;  // 05
		bool          CheckAimFrom(const NiPoint3& a_from) override;                           // 06
		void          Update() override;                                                       // 08

	protected:
		CombatAimController* Clone() const override;  // 09

	public:
		// members
		float         secondaryPriorityDistance;  // 50 - inside this range plus actor extents, secondary priority becomes 5
		std::uint32_t pad54;                      // 54
	};
	static_assert(offsetof(CombatMeleeAimController, secondaryPriorityDistance) == 0x50);
	static_assert(sizeof(CombatMeleeAimController) == 0x58);

	class CombatProjectileAimController : public CombatAimController
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatProjectileAimController;
		inline static constexpr auto VTABLE = VTABLE_CombatProjectileAimController;

		~CombatProjectileAimController() override;                                             // 00
		std::uint32_t GetObjectType() override;                                                // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;                             // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;                             // 04
		bool          CheckAimBetween(const NiPoint3& a_from, const NiPoint3& a_to) override;  // 05
		bool          CheckAimFrom(const NiPoint3& a_from) override;                           // 06
		bool          CheckAimCone(float a_fullAngleDegrees) override;                         // 07
		void          Update() override;                                                       // 08

	protected:
		CombatAimController* Clone() const override;                             // 09
		void                 FinishLoadGame(BGSLoadFormBuffer* a_buf) override;  // 0A

	public:
		// members
		BGSProjectile*        projectile;        // 48
		std::byte             unk50[0x58];       // 50
		NiPointer<NiAVObject> launchObject;      // A8 - resolved again by name after load
		std::byte             unkB0[0x18];       // B0
		BSFixedString         launchObjectName;  // C8
	};
	static_assert(offsetof(CombatProjectileAimController, projectile) == 0x48);
	static_assert(offsetof(CombatProjectileAimController, launchObject) == 0xA8);
	static_assert(offsetof(CombatProjectileAimController, launchObjectName) == 0xC8);
	static_assert(sizeof(CombatProjectileAimController) == 0xD0);

	// This type inherits the ordinary Clone slot, which creates a CombatAimController.
	class CombatDisableAimController : public CombatAimController
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatDisableAimController;
		inline static constexpr auto VTABLE = VTABLE_CombatDisableAimController;

		~CombatDisableAimController() override;  // 00
		std::uint32_t GetObjectType() override;  // 02
	};
	static_assert(sizeof(CombatDisableAimController) == 0x48);
}
#endif
