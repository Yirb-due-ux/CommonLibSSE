#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkVector4.h"

namespace RE
{
	struct hkpSurfaceConstraintInfo
	{
		hkVector4     plane;                    // 00
		hkVector4     velocity;                 // 10
		float         staticFriction;           // 20
		float         extraUpStaticFriction;    // 24
		float         extraDownStaticFriction;  // 28
		float         dynamicFriction;          // 2C
		std::int32_t  priority;                 // 30
		std::uint32_t pad34;                    // 34
		std::uint64_t pad38;                    // 38
	};
	static_assert(sizeof(hkpSurfaceConstraintInfo) == 0x40);

	struct hkpSimplexSolverInput
	{
		hkVector4                 position;            // 00
		hkVector4                 velocity;            // 10
		hkVector4                 maxSurfaceVelocity;  // 20
		hkVector4                 upVector;            // 30
		float                     deltaTime;           // 40
		float                     minDeltaTime;        // 44
		hkpSurfaceConstraintInfo* constraints;         // 48
		std::int32_t              numConstraints;      // 50
		std::uint32_t             pad54;               // 54
		std::uint64_t             pad58;               // 58
	};
	static_assert(sizeof(hkpSimplexSolverInput) == 0x60);

#ifndef SKYRIM_SUPPORT_AE
	class hkpCharacterProxy;
	struct hkpRootCdPoint;

	// SE 1.5.97: B50510 initializes each record except padding. B50720 accumulates time on active planes.
	struct hkpSurfaceConstraintInteraction
	{
		std::uint8_t  touched;          // 00
		std::uint8_t  stopped;          // 01 - Legacy name. SE clears this byte. No independent set observed.
		std::uint16_t pad02;            // 02
		float         surfaceTime;      // 04
		float         penaltyDistance;  // 08
		std::int32_t  status;           // 0C
	};
	static_assert(offsetof(hkpSurfaceConstraintInteraction, surfaceTime) == 0x04);
	static_assert(offsetof(hkpSurfaceConstraintInteraction, status) == 0x0C);
	static_assert(sizeof(hkpSurfaceConstraintInteraction) == 0x10);

	// SE 1.5.97: AC0A03 passes this result to B50480. Its buffer belongs to the caller.
	struct hkpSimplexSolverOutput
	{
		hkVector4                        position;           // 00
		hkVector4                        velocity;           // 10
		float                            deltaTime;          // 20
		std::uint32_t                    pad24;              // 24
		hkpSurfaceConstraintInteraction* planeInteractions;  // 28
	};
	static_assert(offsetof(hkpSimplexSolverOutput, velocity) == 0x10);
	static_assert(offsetof(hkpSimplexSolverOutput, deltaTime) == 0x20);
	static_assert(offsetof(hkpSimplexSolverOutput, planeInteractions) == 0x28);
	static_assert(sizeof(hkpSimplexSolverOutput) == 0x30);

	inline constexpr REL::ID hkpCharacterProxyIntegrateWithCollectorsID{ 61731 };  // SE ABFEF0
	inline constexpr REL::ID hkpCharacterProxyFireConstraintsID{ 61738 };          // SE AC23A0
	inline constexpr REL::ID hkpCharacterProxyAdvanceToContactID{ 61741 };         // SE AC24F0
	inline constexpr REL::ID hkSimplexSolverSolveID{ 63904 };                      // SE B50480
																				   // SE 0xAC09FE passes the proxy's own manifold, which the callee also reads from the proxy.
	using hkpCharacterProxyFireConstraints_t = void(hkpCharacterProxy*, const hkArray<hkpRootCdPoint>&, hkpSimplexSolverInput&);
	using hkSimplexSolverSolve_t = void(const hkpSimplexSolverInput&, hkpSimplexSolverOutput&);
	// SE AC0E75 passes the solve proposal, cast hit, world target and in/out position.
	// The return value is the elapsed time after limiting travel to the swept hit.
	using hkpCharacterProxyAdvanceToContact_t = float(hkpCharacterProxy*, const hkpSimplexSolverOutput&, const hkpRootCdPoint&, const hkVector4&, hkVector4&);
#endif
}
