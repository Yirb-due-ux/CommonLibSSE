#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/A/AITimer.h"
#	include "RE/B/BGSWorldLocation.h"
#	include "RE/B/BSPointerHandle.h"
#	include "RE/C/CombatObject.h"

namespace RE
{
	// SE combat controllers may select either a moving area or a fixed hold position.
	class CombatController;
	class CombatPathingRequest;

	class CombatArea : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatArea;
		inline static constexpr auto VTABLE = VTABLE_CombatArea;

		~CombatArea() override;                            // 00
		void SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04

		// The location overload also checks the space. Touching spheres do not intersect here.
		[[nodiscard]] virtual bool IntersectsLocation(const BGSWorldLocation& a_location, float a_radius) const = 0;  // 05
		[[nodiscard]] virtual bool IntersectsPosition(const NiPoint3& a_position, float a_radius) const = 0;          // 06
		// True only if the original endpoint was inside. Failure may clip the endpoint or reset it to the start.
		// Use a separate endpoint. A zero-length segment on or outside the sphere can write NaNs.
		[[nodiscard]] virtual bool                    ClipEndpoint(const NiPoint3& a_start, NiPoint3& a_end) const = 0;  // 07
		[[nodiscard]] virtual const BGSWorldLocation& GetCenter() const = 0;                                             // 08
		[[nodiscard]] virtual float                   GetRadius() const = 0;                                             // 09
		// Both calls below require a live, attached controller. Removal can leave its back-pointer stale.
		virtual void ApplyToPathingRequest(CombatPathingRequest& a_request) const = 0;  // 0A
		// Calling Update directly bypasses the controller's enabled and updateTimer checks.
		virtual void Update();  // 0B

		// members
		CombatController* controller;   // 10 - borrowed
		TESForm*          source;       // 18 - originating package for hold positions, null for the default area
		AITimer           updateTimer;  // 20
		std::int32_t      priority;     // 28 - selection takes the first highest positive priority
		bool              enabled;      // 2C - required for updates and selection
		bool              eligible;     // 2D - selection only
		std::uint16_t     pad2E;        // 2E
	};
	static_assert(offsetof(CombatArea, controller) == 0x10);
	static_assert(offsetof(CombatArea, source) == 0x18);
	static_assert(offsetof(CombatArea, updateTimer) == 0x20);
	static_assert(offsetof(CombatArea, priority) == 0x28);
	static_assert(offsetof(CombatArea, enabled) == 0x2C);
	static_assert(offsetof(CombatArea, eligible) == 0x2D);
	static_assert(sizeof(CombatArea) == 0x30);

	class CombatAreaRadius : public CombatArea
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaRadius;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaRadius;

		~CombatAreaRadius() override;                                                                                                 // 00
		std::uint32_t                         GetObjectType() override;                                                               // 02
		void                                  SaveGame(BGSSaveGameBuffer* a_buf) override;                                            // 03
		void                                  LoadGame(BGSLoadGameBuffer* a_buf) override;                                            // 04
		[[nodiscard]] bool                    IntersectsLocation(const BGSWorldLocation& a_location, float a_radius) const override;  // 05
		[[nodiscard]] bool                    IntersectsPosition(const NiPoint3& a_position, float a_radius) const override;          // 06
		[[nodiscard]] bool                    ClipEndpoint(const NiPoint3& a_start, NiPoint3& a_end) const override;                  // 07
		[[nodiscard]] const BGSWorldLocation& GetCenter() const override;                                                             // 08
		[[nodiscard]] float                   GetRadius() const override;                                                             // 09
		void                                  ApplyToPathingRequest(CombatPathingRequest& a_request) const override;                  // 0A

		// members
		BGSWorldLocation center;  // 30
		float            radius;  // 48
		std::uint32_t    pad4C;   // 4C
	};
	static_assert(offsetof(CombatAreaRadius, center) == 0x30);
	static_assert(offsetof(CombatAreaRadius, radius) == 0x48);
	static_assert(sizeof(CombatAreaRadius) == 0x50);

	class CombatAreaStandard : public CombatAreaRadius
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaStandard;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaStandard;

		~CombatAreaStandard() override;          // 00
		std::uint32_t GetObjectType() override;  // 02
		void          Update() override;         // 0B
	};
	static_assert(sizeof(CombatAreaStandard) == 0x50);

	class CombatAreaReference : public CombatAreaRadius
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaReference;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaReference;

		~CombatAreaReference() override;                            // 00
		std::uint32_t GetObjectType() override;                     // 02
		void          SaveGame(BGSSaveGameBuffer* a_buf) override;  // 03
		void          LoadGame(BGSLoadGameBuffer* a_buf) override;  // 04
		void          Update() override;                            // 0B

		// members
		ObjectRefHandle reference;             // 50 - a fixed center can have no reference
		AITimer         referenceUpdateTimer;  // 54 - independent of the area update timer
		std::uint32_t   unk5C;                 // 5C
	};
	static_assert(offsetof(CombatAreaReference, reference) == 0x50);
	static_assert(offsetof(CombatAreaReference, referenceUpdateTimer) == 0x54);
	static_assert(sizeof(CombatAreaReference) == 0x60);

	class CombatAreaHoldPosition : public CombatAreaReference
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaHoldPosition;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaHoldPosition;

		~CombatAreaHoldPosition() override;      // 00
		std::uint32_t GetObjectType() override;  // 02
		void          Update() override;         // 0B
	};
	static_assert(sizeof(CombatAreaHoldPosition) == 0x60);
}
#endif
