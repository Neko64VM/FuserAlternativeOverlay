#pragma once
#include "../../includes.h"

//---------------------------------------------------//
// Note: サーバー側と同じ内容にすべき.

struct alignas(0x20) Collision {
	Vector3 vecMin{};
	Vector3 vecMax{};
};

struct alignas(0x10) BoundingBox {
	int left, right, top, bottom;
};

struct alignas(0x20) CBone {
	Vector3 position{};
	uint64_t address[2]{};
};

struct CSkeletonArray {
	CBone bone[28]{};
};

class CEntity
{
public:
	// pointer
	uintptr_t m_address{ 0 };
	uintptr_t m_pCSPlayerPawn{ 0 };
	uintptr_t m_pGameSceneNode{ 0 };
	uintptr_t m_pCollision{ 0 };
	uintptr_t m_pClippingWeapon{ 0 };
	uintptr_t m_pBoneArray{ 0 };

	// data
	int m_iTeamNum{ 0 };
	int m_iHealth{ 0 };
	int m_iMaxHealth{ 0 };
	char m_szPlayerName[32]{};
	char m_szWeaponName[32]{};
	Vector2 m_angEyeAngles{};
	Vector3 m_vOldOrigin{ 0.f, 0.f, 0.f };
	Collision m_vecCollision{};

	// function
	BoundingBox GetBoundingBoxData(Matrix& ViewMatrix, const Vector2 screenSize);
};

enum CBoneID
{
	BONE_HEAD = 6,
	BONE_NECK = 5,
	BONE_SPINE = 4,
	BONE_SPINE_1 = 2,
	BONE_HIP = 0,
	BONE_LEFT_SHOULDER = 8,
	BONE_LEFT_ARM = 9,
	BONE_LEFT_HAND = 10,
	BONE_RIGHT_SHOULDER = 13,
	BONE_RIGHT_ARM = 14,
	BONE_RIGHT_HAND = 15,
	BONE_LEFT_HIP = 22,
	BONE_LEFT_KNEE = 23,
	BONE_LEFT_FEET = 24,
	BONE_RIGHT_HIP = 25,
	BONE_RIGHT_KNEE = 26,
	BONE_RIGHT_FEET = 27,
};

//---------------------------------------------------//

extern bool Vec2_Empty(const Vector2& value);
extern bool Vec3_Empty(const Vector3& value);
extern void NormalizeAngles(Vector2& angle);
extern Vector2 CalcAngle(const Vector3& src, const Vector3& dst);
extern bool WorldToScreen(Matrix ViewMatrix, const Vector2& screenSize, const Vector3 vIn, Vector2& vOut);