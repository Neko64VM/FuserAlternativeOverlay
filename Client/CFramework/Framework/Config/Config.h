#pragma once
#include "../ImGui/imgui.h"
#include "../includes.h"
using json = nlohmann::json;

// Global vars
struct Global
{
    // System
    bool m_bShowMenu{ false };

    // Window Data
    HWND m_hGameHwnd{ NULL };
    int m_iWidth{ 0 };
    int m_iHeigh{ 0 };
    POINT m_vPoint{};

    // KeyData
    DWORD m_dwMenuKey{ VK_INSERT };

    // Visual
    bool m_bVisualEnable{ true };
    bool m_bRadarEnable{ true };
    bool m_bDrawTeam{ false };
    bool m_bBox{ true };
    bool m_bFilled{ false };
    bool m_bLine{ false };
    bool m_bSkeleton{ true };
    bool m_bHealth{ true };
    bool m_bDistance{ true };
    bool m_bName{ true };
    bool m_bWeapon{ true };
    float m_fRadarScale{ 11.f };
    int m_iBoxMode{ 1 };
    int m_fMaxDistance{ 100 };

    // Misc
    bool m_bCrosshairEnable{ false };
    int m_iCrosshairSize{ 5 };
    int m_iCrosshairMode{ 0 };
    int m_iMaxFramerate{ 185 };

    // Colors
    float m_flGlobalAlpha{ 0.925f };
    float m_flShadowAlpha{ 0.235f };
    ImColor m_Color_ESP_Team{ 0.f, 0.75f, 1.f, m_flGlobalAlpha };
    ImColor m_Color_ESP_Enemy{ 1.f, 1.f, 1.f, m_flGlobalAlpha };
    ImColor m_Color_ESP_Shadow{ 0.f, 0.f, 0.f, m_flShadowAlpha };
    ImColor m_Color_AimFOV{ 1.f, 1.f, 1.f, 0.35f };
    ImColor m_Color_Crosshair{ 0.f, 1.f, 0.f, 1.f };
};

class ConfigManager
{
private:
    std::string m_szConfigPath;
    json GetDefaultConfig();
public:
    // AppData\Local 内に作るフォルダの名前
    bool InitConfigSystem(const std::string configDirName);
    bool InitConfigSystem(const std::string baseDirName, const std::string configDirName);
    bool CreateNewConfig(const std::string& configName);
    void DeleteConfig(const std::string& configName);
    std::vector<std::string> GetFileList(); // ConfigDir内の設定ファイル一覧を取得
    void LoadSetting(const std::string filename);
    void SaveSetting(const std::string filename);
};

extern std::atomic<bool> g_ApplicationActive;
extern Global g;
extern ConfigManager config;