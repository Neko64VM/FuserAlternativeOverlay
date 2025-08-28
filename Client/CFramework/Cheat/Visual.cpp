#include "CFramework.h"
#include <cmath>
#include <algorithm>

#define M_PI 3.14159265358979323846

auto g_gui = std::make_unique<Renderer>();

// 厳密には違うけどね
bool InScreen(const BoundingBox* box) {
    return !(box->top == 0 && box->bottom == 0 && box->left == 0 && box->right == 0); 
}

void CFramework::RenderInfo()
{
    g_gui->String(Vector2(3.f, 3.f), g_gui->TEXT_COLOR, 1.f, std::to_string((int)ImGui::GetIO().Framerate).c_str()); // framerate
}

void CFramework::RenderESP()
{
    packet_t data;
    {
        std::lock_guard<std::mutex> lock(mtx);
        data = latestData;
    }

    CEntity local = data.LocalPlayer;
    Matrix ViewMatrix = data.ViewMatrix;
    const Vector2 screen_size = data.windowSize;
    g.m_iWidth = screen_size.x;
    g.m_iHeigh = screen_size.y;

    // Radar size and position
    static Vector2 s_radar_size{ 250.f, 250.f };
    static Vector2 s_radar_pos{ screen_size.x - (s_radar_size.x + 25.f) , 25.f };
    static Vector2 s_radar_center{ s_radar_pos.x + s_radar_size.x / 2.f, s_radar_pos.y + s_radar_size.y / 2.f };

    // Radar frame
    if (g.m_bRadarEnable)
    {
        //g_gui->Rect(Vector2(s_radar_pos), Vector2(s_radar_pos + s_radar_size), COLOR_RADAR_FRAME);
    //g_gui->CircleFilled(s_radar_center, 3.f, COLOR_RADAR_FRAME, 1.f);
        g_gui->Line(Vector2(s_radar_center.x, s_radar_pos.y), Vector2(s_radar_center.x, s_radar_pos.y + s_radar_size.y), COLOR_RADAR_FRAME, 1.f);
        g_gui->Line(Vector2(s_radar_pos.x, s_radar_center.y), Vector2(s_radar_pos.x + s_radar_size.x, s_radar_center.y), COLOR_RADAR_FRAME, 1.f);
    }

    // Circle
    for (int r = 1; 3 > r; r++) {
        g_gui->Circle(s_radar_center, 50.f * r, COLOR_RADAR_FRAME);
    }

    // ESP Loop
    for (int i = 0; i < 32; i++)
    {
        CEntity entity = data.EntityList[i];

        if (Vec3_Empty(entity.m_vOldOrigin)) // ToDo.
            continue;
        else if (!g.m_bDrawTeam && local.m_iTeamNum == entity.m_iTeamNum)
            continue;

        const float flDistance = (local.m_vOldOrigin - entity.m_vOldOrigin).Length() * 0.01905f; // get distance

        // set color
        ImColor shadow_color = g_gui->ApplyAlpha(g.m_Color_ESP_Shadow, g.m_flShadowAlpha); // color + alpha
        ImColor visualColor = g_gui->ApplyAlpha(local.m_iTeamNum == entity.m_iTeamNum ? g.m_Color_ESP_Team : g.m_Color_ESP_Enemy, g.m_flGlobalAlpha);

        // Get Sizes #1
        const BoundingBox bbox = entity.GetBoundingBoxData(ViewMatrix, screen_size);

        bool renderSkip = false;

        if (!InScreen(&bbox))
            renderSkip = true;

        if (!renderSkip) 
        {
            // Get Sizes #2
            const int Height = bbox.bottom - bbox.top;
            const int Width = bbox.right - bbox.left;
            const int Center = (bbox.right - bbox.left) / 2.f;
            const int bScale = (bbox.right - bbox.left) / 3.f;

            if (g.m_bLine) {
                g_gui->Line(Vector2(screen_size.x / 2.f, screen_size.y), Vector2(bbox.right - (Width / 2), bbox.bottom), visualColor, 1.f); // Snapline
            }

            if (g.m_bBox)
            {
                if (g.m_bFilled) {
                    g_gui->RectFilled(bbox.left, bbox.top, bbox.right, bbox.bottom, shadow_color, g.m_flShadowAlpha); // Filled
                }

                switch (g.m_iBoxMode)
                {
                case 0:
                    g_gui->Rect(Vector2(bbox.left, bbox.top), Vector2(bbox.right, bbox.bottom), visualColor); // SimpleBox
                    break;
                case 1:
                    g_gui->CorneredBox(Vector2(bbox.left, bbox.top), Vector2(bbox.right, bbox.bottom), bScale, visualColor); // CoenerdBox
                    break;
                }
            }

            /*
            // Skeleton - ToDo
            if (g.bSkeleton)
            {
                CSkeletonArray bArray = entity.GetBoneList();

                // レンダリング
                Vector2 pHead{}, pNeck{};
                if (WorldToScreen(ViewMatrix, g.rcSize, bArray.bone[BONE_HEAD].position, pHead) && WorldToScreen(ViewMatrix, g.rcSize, bArray.bone[BONE_NECK].position, pNeck))
                {
                    // 頭の円
                    g_gui->Circle(pHead, (pNeck.y - pHead.y) * 1.25, visualColor);

                    // 線を引くためのペアを作成する
                    const Vector3 skeleton_list[][2] = {
                        { bArray.bone[BONE_NECK].position, bArray.bone[BONE_HIP].position },
                        { bArray.bone[BONE_NECK].position, bArray.bone[BONE_LEFT_SHOULDER].position },
                        { bArray.bone[BONE_LEFT_SHOULDER].position, bArray.bone[BONE_LEFT_ARM].position },
                        { bArray.bone[BONE_LEFT_ARM].position, bArray.bone[BONE_LEFT_HAND].position },
                        { bArray.bone[BONE_NECK].position, bArray.bone[BONE_RIGHT_SHOULDER].position },
                        { bArray.bone[BONE_RIGHT_SHOULDER].position, bArray.bone[BONE_RIGHT_ARM].position },
                        { bArray.bone[BONE_RIGHT_ARM].position, bArray.bone[BONE_RIGHT_HAND].position },
                        { bArray.bone[BONE_HIP].position, bArray.bone[BONE_LEFT_KNEE].position },
                        { bArray.bone[BONE_LEFT_KNEE].position, bArray.bone[BONE_LEFT_FEET].position },
                        { bArray.bone[BONE_HIP].position, bArray.bone[BONE_RIGHT_KNEE].position },
                        { bArray.bone[BONE_RIGHT_KNEE].position, bArray.bone[BONE_RIGHT_FEET].position }
                    };

                    // WorldToScreenを行い各ペアをレンダリングする.
                    for (int j = 0; j < 11; j++)
                    {
                        Vector2 vOut0{}, vOut1{};
                        if (!WorldToScreen(ViewMatrix, g.rcSize, skeleton_list[j][0], vOut0) ||
                            !WorldToScreen(ViewMatrix, g.rcSize, skeleton_list[j][1], vOut1))
                            break;

                        g_gui->Line(vOut0, vOut1, visualColor);
                    }
                }
            }
            */

            if (g.m_bHealth) {
                g_gui->HealthBar(bbox.left - 3, bbox.bottom + 1, 1, -Height - 1, entity.m_iHealth, entity.m_iMaxHealth, shadow_color, g.m_flGlobalAlpha); // Healthbar
            }

            if (g.m_bName) {
                g_gui->StringEx(Vector2(bbox.right - Center - (ImGui::CalcTextSize(entity.m_szPlayerName).x / 2.f), bbox.top - (ImGui::GetFontSize())), shadow_color, g.m_flGlobalAlpha, ImGui::GetFontSize(), entity.m_szPlayerName); // Name
            }

            if (g.m_bDistance || g.m_bWeapon)
            {
                std::string szResult;

                if (g.m_bDistance)
                    szResult += "[ " + std::to_string((int)flDistance) + "m ]";

                if (g.m_bWeapon)
                    szResult += " " + std::string(entity.m_szWeaponName);

                if (g.m_bDistance || g.m_bWeapon && szResult.size() > 0)
                    g_gui->StringEx(Vector2(bbox.right - Center - (ImGui::CalcTextSize(szResult.c_str()).x / 2.f), bbox.bottom + 1), shadow_color, g.m_flGlobalAlpha, ImGui::GetFontSize(), szResult.c_str()); // Dist & Weapon
            }
        }

        // 2D Radar
        if (g.m_bRadarEnable)
        {
            Vector3 delta = entity.m_vOldOrigin - local.m_vOldOrigin;
            float yaw = local.m_angEyeAngles.y * (M_PI / 180.f); // ToRadian
            float cosYaw = cosf(yaw);
            float sinYaw = sinf(yaw);

            Vector2 rotated{
                delta.y * cosYaw - delta.x * sinYaw,
                delta.y * sinYaw + delta.x * cosYaw
            };

            rotated /= 12.f;
            rotated *= -1.f;
            rotated += s_radar_center;
            rotated.x = std::clamp(rotated.x, s_radar_pos.x, s_radar_pos.x + s_radar_size.x);
            rotated.y = std::clamp(rotated.y, s_radar_pos.y, s_radar_pos.y + s_radar_size.y);

            g_gui->CircleFilled(rotated, 3.f, visualColor, g.m_flGlobalAlpha);
        }
    }
}