#pragma once

#ifndef SKYRIM_SUPPORT_AE

#	include "RE/H/hkTransform.h"
#	include "RE/H/hkpConvexShape.h"
#	include "RE/H/hkpSingleShapeContainer.h"

namespace RE
{
	// Borrow these SE shapes only while the world read lock and the shape remain live.
	class hkpHeightFieldShape : public hkpShape
	{
	public:
		hkpHeightFieldShape() = delete;
	};
	static_assert(sizeof(hkpHeightFieldShape) == 0x20);

	class hkpPlaneShape : public hkpHeightFieldShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpPlaneShape;
		inline static constexpr auto VTABLE = VTABLE_hkpPlaneShape;
		hkpPlaneShape() = delete;

		// CastRay 140A5C050 evaluates normal.xyz dot point + w. GetAabb 140A5BF90 uses center and half extents.
		hkVector4 plane;
		hkVector4 aabbCenter;
		hkVector4 aabbHalfExtents;
	};
	static_assert(offsetof(hkpPlaneShape, plane) == 0x20);
	static_assert(offsetof(hkpPlaneShape, aabbCenter) == 0x30);
	static_assert(offsetof(hkpPlaneShape, aabbHalfExtents) == 0x40);
	static_assert(sizeof(hkpPlaneShape) == 0x50);

	class hkpCylinderShape : public hkpConvexShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpCylinderShape;
		inline static constexpr auto VTABLE = VTABLE_hkpCylinderShape;
		hkpCylinderShape() = delete;

		// GetCollisionSpheres 140A64570 forms the two rings from these endpoints and the cylinder radius.
		float     cylinderRadius;
		std::byte unk2C[4];
		hkVector4 vertexA;
		hkVector4 vertexB;
		std::byte unk50[0x20];
	};
	static_assert(offsetof(hkpCylinderShape, cylinderRadius) == 0x28);
	static_assert(offsetof(hkpCylinderShape, vertexA) == 0x30);
	static_assert(offsetof(hkpCylinderShape, vertexB) == 0x40);
	static_assert(sizeof(hkpCylinderShape) == 0x70);

	class hkpTransformShape : public hkpShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpTransformShape;
		inline static constexpr auto VTABLE = VTABLE_hkpTransformShape;
		hkpTransformShape() = delete;

		// GetAabb 140A67E60 composes the parent matrix with transform, then calls childShape->GetAabbImpl.
		hkpSingleShapeContainer child;
		std::byte               unk30[0x20];
		hkTransform             transform;
	};
	static_assert(offsetof(hkpTransformShape, child) == 0x20);
	static_assert(offsetof(hkpTransformShape, transform) == 0x50);
	static_assert(sizeof(hkpTransformShape) == 0x90);

	class hkpConvexTransformShapeBase : public hkpConvexShape
	{
	public:
		hkpConvexTransformShapeBase() = delete;
		hkpSingleShapeContainer child;
		std::byte               unk38[8];
	};
	static_assert(offsetof(hkpConvexTransformShapeBase, child) == 0x28);
	static_assert(sizeof(hkpConvexTransformShapeBase) == 0x40);

	class hkpConvexTransformShape : public hkpConvexTransformShapeBase
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpConvexTransformShape;
		inline static constexpr auto VTABLE = VTABLE_hkpConvexTransformShape;
		hkpConvexTransformShape() = delete;
		hkTransform transform;  // GetCollisionSpheres 140A63270 applies the three columns and translation.
	};
	static_assert(offsetof(hkpConvexTransformShape, transform) == 0x40);
	static_assert(sizeof(hkpConvexTransformShape) == 0x80);

	class hkpConvexTranslateShape : public hkpConvexTransformShapeBase
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpConvexTranslateShape;
		inline static constexpr auto VTABLE = VTABLE_hkpConvexTranslateShape;
		hkpConvexTranslateShape() = delete;
		hkVector4 translation;  // GetCollisionSpheres 140A639C0 adds this to each child sphere.
	};
	static_assert(offsetof(hkpConvexTranslateShape, translation) == 0x40);
	static_assert(sizeof(hkpConvexTranslateShape) == 0x50);
}
#endif
