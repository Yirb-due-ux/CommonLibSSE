#pragma once

#ifndef SKYRIM_SUPPORT_AE
#	include "RE/H/hkArray.h"
#	include "RE/H/hkQsTransform.h"

// Bone and chain mappings between two skeletons.
namespace RE
{
	class hkaSkeleton;

	// SE 1.5.97 D4320 registers members at 1744790.
	struct hkaSkeletonMapperDataSimpleMapping
	{
		std::int16_t  boneA;            // 00
		std::int16_t  boneB;            // 02
		std::uint8_t  pad04[12];        // 04
		hkQsTransform aFromBTransform;  // 10
	};
	static_assert(offsetof(hkaSkeletonMapperDataSimpleMapping, boneA) == 0x00);
	static_assert(offsetof(hkaSkeletonMapperDataSimpleMapping, boneB) == 0x02);
	static_assert(offsetof(hkaSkeletonMapperDataSimpleMapping, aFromBTransform) == 0x10);
	static_assert(alignof(hkaSkeletonMapperDataSimpleMapping) == 0x10);
	static_assert(sizeof(hkaSkeletonMapperDataSimpleMapping) == 0x40);

	// SE 1.5.97 D4230 registers members at 1744830.
	struct hkaSkeletonMapperDataChainMapping
	{
		std::int16_t  startBoneA;            // 00
		std::int16_t  endBoneA;              // 02
		std::int16_t  startBoneB;            // 04
		std::int16_t  endBoneB;              // 06
		std::uint8_t  pad08[8];              // 08
		hkQsTransform startAFromBTransform;  // 10
		hkQsTransform endAFromBTransform;    // 40
	};
	static_assert(offsetof(hkaSkeletonMapperDataChainMapping, startBoneA) == 0x00);
	static_assert(offsetof(hkaSkeletonMapperDataChainMapping, endBoneA) == 0x02);
	static_assert(offsetof(hkaSkeletonMapperDataChainMapping, startBoneB) == 0x04);
	static_assert(offsetof(hkaSkeletonMapperDataChainMapping, endBoneB) == 0x06);
	static_assert(offsetof(hkaSkeletonMapperDataChainMapping, startAFromBTransform) == 0x10);
	static_assert(offsetof(hkaSkeletonMapperDataChainMapping, endAFromBTransform) == 0x40);
	static_assert(alignof(hkaSkeletonMapperDataChainMapping) == 0x10);
	static_assert(sizeof(hkaSkeletonMapperDataChainMapping) == 0x70);

	// SE 1.5.97 D4290 registers members at 1DFF300.
	struct hkaSkeletonMapperData
	{
		enum class MappingType : std::int32_t
		{
			kRagdoll = 0,
			kRetargeting = 1
		};

		hkaSkeleton*                                skeletonA;               // 00
		hkaSkeleton*                                skeletonB;               // 08
		hkArray<hkaSkeletonMapperDataSimpleMapping> simpleMappings;          // 10
		hkArray<hkaSkeletonMapperDataChainMapping>  chainMappings;           // 20
		hkArray<std::int16_t>                       unmappedBones;           // 30
		hkQsTransform                               extractedMotionMapping;  // 40
		bool                                        keepUnmappedLocal;       // 70
		std::uint8_t                                pad71[3];                // 71
		MappingType                                 mappingType;             // 74
		std::uint8_t                                pad78[8];                // 78
	};
	static_assert(offsetof(hkaSkeletonMapperData, skeletonA) == 0x00);
	static_assert(offsetof(hkaSkeletonMapperData, skeletonB) == 0x08);
	static_assert(offsetof(hkaSkeletonMapperData, simpleMappings) == 0x10);
	static_assert(offsetof(hkaSkeletonMapperData, chainMappings) == 0x20);
	static_assert(offsetof(hkaSkeletonMapperData, unmappedBones) == 0x30);
	static_assert(offsetof(hkaSkeletonMapperData, extractedMotionMapping) == 0x40);
	static_assert(offsetof(hkaSkeletonMapperData, keepUnmappedLocal) == 0x70);
	static_assert(offsetof(hkaSkeletonMapperData, mappingType) == 0x74);
	static_assert(alignof(hkaSkeletonMapperData) == 0x10);
	static_assert(sizeof(hkaSkeletonMapperData) == 0x80);
}
#endif
