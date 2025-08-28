#include "GameSDK.h"

bool Vec2_Empty(const Vector2& value)
{
    return value == Vector2();
}

bool Vec3_Empty(const Vector3& value)
{
    return value == Vector3();
}

void NormalizeAngles(Vector2& angle)
{
    while (angle.x > 89.0f)
        angle.x -= 180.f;

    while (angle.x < -89.0f)
        angle.x += 180.f;

    while (angle.y > 180.f)
        angle.y -= 360.f;

    while (angle.y < -180.f)
        angle.y += 360.f;
}

Vector2 CalcAngle(const Vector3& src, const Vector3& dst)
{
    Vector2 angle{};
    Vector3 delta = Vector3((src.x - dst.x), (src.y - dst.y), (src.z - dst.z));

    double distance = sqrt(delta.x * delta.x + delta.y * delta.y);

    angle.x = atan(delta.z / distance) * (180.0f / 3.1415926535);
    angle.y = atan(delta.y / delta.x) * (180.0f / 3.1415926535);

    if (delta.x >= 0.0) angle.y += 180.0f;

    return angle;
}

bool WorldToScreen(Matrix ViewMatrix, const Vector2& screenSize, const Vector3 vIn, Vector2& vOut)
{
    float w = ViewMatrix.m[3][0] * vIn.x + ViewMatrix.m[3][1] * vIn.y + ViewMatrix.m[3][2] * vIn.z + ViewMatrix.m[3][3];

    if (w < 0.001)
        return false;

    vOut.x = ViewMatrix.m[0][0] * vIn.x + ViewMatrix.m[0][1] * vIn.y + ViewMatrix.m[0][2] * vIn.z + ViewMatrix.m[0][3];
    vOut.y = ViewMatrix.m[1][0] * vIn.x + ViewMatrix.m[1][1] * vIn.y + ViewMatrix.m[1][2] * vIn.z + ViewMatrix.m[1][3];

    float invw = 1.f / w;

    vOut.x *= invw;
    vOut.y *= invw;

    float x = screenSize.x / 2;
    float y = screenSize.y / 2;

    x += 0.5 * vOut.x * screenSize.x + 0.5;
    y -= 0.5 * vOut.y * screenSize.y + 0.5;

    vOut.x = x;
    vOut.y = y;

    return true;
}

BoundingBox CEntity::GetBoundingBoxData(Matrix& ViewMatrix, const Vector2 screenSize)
{
    RECT size;
    size.right = 1920;
    size.bottom = 1080;

    BoundingBox bbOut{};
    Vector3 min = m_vecCollision.vecMin + m_vOldOrigin;
    Vector3 max = m_vecCollision.vecMax + m_vOldOrigin;

    Vector2 flb, brt, blb, frt, frb, brb, blt, flt;

    Vector3 points[8] = { Vector3(min.x, min.y, min.z), Vector3(min.x, max.y, min.z), Vector3(max.x, max.y, min.z),
                Vector3(max.x, min.y, min.z), Vector3(max.x, max.y, max.z), Vector3(min.x, max.y, max.z),
                Vector3(min.x, min.y, max.z), Vector3(max.x, min.y, max.z) };

    if (!WorldToScreen(ViewMatrix, screenSize, points[3], flb) || !WorldToScreen(ViewMatrix, screenSize, points[5], brt) ||
        !WorldToScreen(ViewMatrix, screenSize, points[0], blb) || !WorldToScreen(ViewMatrix, screenSize, points[4], frt) ||
        !WorldToScreen(ViewMatrix, screenSize, points[2], frb) || !WorldToScreen(ViewMatrix, screenSize, points[1], brb) ||
        !WorldToScreen(ViewMatrix, screenSize, points[6], blt) || !WorldToScreen(ViewMatrix, screenSize, points[7], flt))
        return bbOut;

    Vector2 vec2_array[]{ flb, brt, blb, frt, frb, brb, blt, flt };
    bbOut = BoundingBox(flb.x, flb.x, flb.y, flb.y);

    for (auto j = 1; j < 8; ++j)
    {
        if (bbOut.left > vec2_array[j].x)
            bbOut.left = vec2_array[j].x;
        if (bbOut.bottom < vec2_array[j].y)
            bbOut.bottom = vec2_array[j].y;
        if (bbOut.right < vec2_array[j].x)
            bbOut.right = vec2_array[j].x;
        if (bbOut.top > vec2_array[j].y)
            bbOut.top = vec2_array[j].y;
    }

    return bbOut;
}