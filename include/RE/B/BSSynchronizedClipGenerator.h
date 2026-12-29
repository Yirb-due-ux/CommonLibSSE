#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/B/BSPointerHandle.h"
#	include "RE/H/hkQsTransform.h"
#	include "RE/H/hkbGenerator.h"

// Synchronized clip alignment, character roles and mark progress.
namespace RE
{
	class BGSSynchronizedAnimationManager;

	// SE 1.5.97 D25C0 registers members at 1737450.
	class BSSynchronizedClipGenerator : public hkbGenerator
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSSynchronizedClipGenerator;
		inline static constexpr auto VTABLE = VTABLE_BSSynchronizedClipGenerator;

		BSSynchronizedClipGenerator(const BSSynchronizedClipGenerator&) = delete;
		BSSynchronizedClipGenerator& operator=(const BSSynchronizedClipGenerator&) = delete;
		~BSSynchronizedClipGenerator() override;  // 00

		// Resolve through the live manager. The returned handle does not keep the lead alive.
		[[nodiscard]] static ObjectRefHandle GetLeadForSceneContaining(const ObjectRefHandle& a_member)
		{
			static REL::Relocation<BGSSynchronizedAnimationManager**> singleton{ REL::ID(514960) };  // BGSSynchronizedAnimationManager singleton, SE 0x2EFF990
			auto                                                      manager = *singleton;
			ObjectRefHandle                                           lead;
			if (!manager || !a_member) {
				return lead;
			}

			using func_t = ObjectRefHandle* (*)(const BGSSynchronizedAnimationManager*, ObjectRefHandle&, const ObjectRefHandle&);
			static REL::Relocation<func_t> func{ REL::ID(32056) };  // BGSSynchronizedAnimationManager::GetLeadForSceneContaining, SE 0x4EDAA0
			func(manager, lead, a_member);
			return lead;
		}

		std::uint8_t pad48[8];                       // 48
		alignas(16) hkbGenerator* pClipGenerator;    // 50
		const char*   SyncAnimPrefix;                // 58
		bool          bSyncClipIgnoreMarkPlacement;  // 60
		std::uint8_t  pad61[3];                      // 61
		float         fGetToMarkTime;                // 64
		float         fMarkErrorThreshold;           // 68
		bool          bLeadCharacter;                // 6C
		bool          bReorientSupportChar;          // 6D
		bool          bApplyMotionFromRoot;          // 6E
		std::uint8_t  pad6F[1];                      // 6F
		void*         pSyncScene;                    // 70
		std::uint8_t  pad78[8];                      // 78
		hkQsTransform StartMarkWS;                   // 80
		hkQsTransform EndMarkWS;                     // B0
		hkQsTransform StartMarkMS;                   // E0
		float         fCurrentLerp;                  // 110
		std::uint8_t  pad114[4];                     // 114
		void*         pLocalSyncBinding;             // 118
		void*         pEventMap;                     // 120
		std::int16_t  sAnimationBindingIndex;        // 128
		bool          bAtMark;                       // 12A
		bool          bAllCharactersInScene;         // 12B
		bool          bAllCharactersAtMarks;         // 12C
		std::uint8_t  pad12D[3];                     // 12D
	};
	static_assert(offsetof(BSSynchronizedClipGenerator, pClipGenerator) == 0x50);
	static_assert(offsetof(BSSynchronizedClipGenerator, SyncAnimPrefix) == 0x58);
	static_assert(offsetof(BSSynchronizedClipGenerator, bSyncClipIgnoreMarkPlacement) == 0x60);
	static_assert(offsetof(BSSynchronizedClipGenerator, fGetToMarkTime) == 0x64);
	static_assert(offsetof(BSSynchronizedClipGenerator, fMarkErrorThreshold) == 0x68);
	static_assert(offsetof(BSSynchronizedClipGenerator, bLeadCharacter) == 0x6C);
	static_assert(offsetof(BSSynchronizedClipGenerator, bReorientSupportChar) == 0x6D);
	static_assert(offsetof(BSSynchronizedClipGenerator, bApplyMotionFromRoot) == 0x6E);
	static_assert(offsetof(BSSynchronizedClipGenerator, pSyncScene) == 0x70);
	static_assert(offsetof(BSSynchronizedClipGenerator, StartMarkWS) == 0x80);
	static_assert(offsetof(BSSynchronizedClipGenerator, EndMarkWS) == 0xB0);
	static_assert(offsetof(BSSynchronizedClipGenerator, StartMarkMS) == 0xE0);
	static_assert(offsetof(BSSynchronizedClipGenerator, fCurrentLerp) == 0x110);
	static_assert(offsetof(BSSynchronizedClipGenerator, pLocalSyncBinding) == 0x118);
	static_assert(offsetof(BSSynchronizedClipGenerator, pEventMap) == 0x120);
	static_assert(offsetof(BSSynchronizedClipGenerator, sAnimationBindingIndex) == 0x128);
	static_assert(offsetof(BSSynchronizedClipGenerator, bAtMark) == 0x12A);
	static_assert(offsetof(BSSynchronizedClipGenerator, bAllCharactersInScene) == 0x12B);
	static_assert(offsetof(BSSynchronizedClipGenerator, bAllCharactersAtMarks) == 0x12C);
	static_assert(alignof(BSSynchronizedClipGenerator) == 0x10);
	static_assert(sizeof(BSSynchronizedClipGenerator) == 0x130);
}
#endif
