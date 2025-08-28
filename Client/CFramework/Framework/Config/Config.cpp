#include <fstream>
#include <shlobj.h>
#include "Config.h"

Global g;
ConfigManager config;
std::atomic<bool> g_ApplicationActive(true);

// Default Config
json ConfigManager::GetDefaultConfig()
{
    return json{
        // Keys
        { "MenuKey", VK_INSERT },
        // Visual
        { "VisualEnable", true },
        { "DrawTeam", false },
        { "bBox", true },
        { "bFilled", false },
        { "bLine", false },
        { "bSkeleton", true },
        { "bHealth", true },
        { "bDistance", true },
        { "bName", true },
        { "bWeapon", true },
        { "BoxMode", 1 },
        { "MaxDistance", 100 },
        // Misc
        { "CrosshairEnable", false },
        { "CrosshairSize", 5 },
        { "CrosshairMode", 0 },
        { "MaxFramerate", 144 },
        // Color
        { "GlobalAlpha", 0.925f },
        { "ShadowAlpha", 0.235f },
        { "Col_ESP_Team", { 
            {"r", 0.f },
            {"g", 0.75f },
            {"b", 1.f },
            {"a", 0.925f }}},
        { "Col_ESP_Enemy", {
            {"r", 1.f },
            {"g", 1.f },
            {"b", 1.f },
            {"a", 0.925f }}},

        { "Col_ESP_AimTarget", {
            {"r", 1.f },
            {"g", 0.f },
            {"b", 0.f },
            {"a", 0.925f }}},
        { "Col_ESP_Shadow", {
            {"r", 0.f },
            {"g", 0.f },
            {"b", 0.f },
            {"a", 0.235f }}},

        { "Col_AimFOV", {
            {"r", 1.f },
            {"g", 1.f },
            {"b", 1.f },
            {"a", 0.35f }}},
        { "Col_Crosshair", {
            {"r", 0.f },
            {"g", 1.f },
            {"b", 0.f },
            {"a", 1.f }}},
    };
}

std::vector<std::string> ConfigManager::GetFileList()
{
    std::vector<std::string> configList;

    for (const auto& entry : std::filesystem::directory_iterator(m_szConfigPath))
    {
        if (entry.is_regular_file())
        {
            auto path = entry.path();
            if (path.extension() == ".json")
                configList.push_back(path.filename().string());
        }
    }

    return configList;
}

bool ConfigManager::CreateNewConfig(const std::string& configName)
{
    std::string newConfig = m_szConfigPath + "\\" + configName + ".json";

    // jsonがない場合はファイルを作成
    if (!utils::file::IsExistsFile(newConfig))
    {
        // ファイルを作成
        std::ofstream fFile(newConfig);
        fFile.close();

        // jsonに書き込む
        std::ifstream in(newConfig);
        if (!in || in.peek() == std::ifstream::traits_type::eof())
        {
            std::ofstream out(newConfig);
            out << this->GetDefaultConfig().dump(4); // インデント (4)

            return true;
        }
    }

    return false;
}

void ConfigManager::DeleteConfig(const std::string& configName)
{
    std::string delConfig = m_szConfigPath + "\\" + configName;

    if (utils::file::IsExistsFile(delConfig)) {
        std::filesystem::remove(delConfig);
    }
}

bool ConfigManager::InitConfigSystem(const std::string configDirName)
{
    // 各種Pathを取得 (AppData)
    m_szConfigPath = utils::file::GetAppDataPath(FOLDERID_LocalAppData) + "\\" + configDirName;

    // ドライブのルートの文字列が含まれていなかったら / Config用のディレクトリが存在しなかったら作成
    if (m_szConfigPath.find(":\\") == std::string::npos)
        return false;
    else if (!utils::file::IsExistsDirectory(m_szConfigPath))
        std::filesystem::create_directory(m_szConfigPath);

    std::string defaultConfig = m_szConfigPath + "\\" + "default.json";

    // jsonがない場合はファイルを作成
    if (!utils::file::IsExistsFile(defaultConfig))
    {
        // ファイルを作成
        std::ofstream fFile(defaultConfig);
        fFile.close();

        // jsonに書き込む
        std::ifstream in(defaultConfig);
        if (!in || in.peek() == std::ifstream::traits_type::eof())
        {
            std::ofstream out(defaultConfig);
            out << this->GetDefaultConfig().dump(4); // インデント (4)
        }
    }

    // config.jsonから設定をロード
    config.LoadSetting("default.json");
}

bool ConfigManager::InitConfigSystem(const std::string baseDirName, const std::string configDirName)
{
    // 各種Pathを取得 (AppData)
    std::string baseDir = utils::file::GetAppDataPath(FOLDERID_LocalAppData) + "\\" + baseDirName;
    m_szConfigPath = baseDir + "\\" + configDirName;

    if (!utils::file::IsExistsDirectory(baseDir))
        std::filesystem::create_directory(baseDir);
    if (!utils::file::IsExistsDirectory(m_szConfigPath))
        std::filesystem::create_directory(m_szConfigPath);

    // ドライブのルートの文字列が含まれていなかったら / Config用のディレクトリが存在しなかったら作成
    if (m_szConfigPath.find(":\\") == std::string::npos)
        return false;
    else if (!utils::file::IsExistsDirectory(m_szConfigPath))
        std::filesystem::create_directory(m_szConfigPath);

    std::string defaultConfig = m_szConfigPath + "\\" + "default.json";

    // jsonがない場合はファイルを作成
    if (!utils::file::IsExistsFile(defaultConfig))
    {
        // ファイルを作成
        std::ofstream fFile(defaultConfig);
        fFile.close();

        // jsonに書き込む
        std::ifstream in(defaultConfig);
        if (!in || in.peek() == std::ifstream::traits_type::eof())
        {
            std::ofstream out(defaultConfig);
            out << this->GetDefaultConfig().dump(4); // インデント (4)
        }
    }

    // config.jsonから設定をロード
    config.LoadSetting("default.json");
}

void ConfigManager::LoadSetting(const std::string filename)
{
    std::string configPath = m_szConfigPath + "\\" + filename;
    std::ifstream file(configPath);

    if (file.good()) {
        json JSON;
        file >> JSON;

        try
        {
            // Keys
            g.m_dwMenuKey = JSON["MenuKey"];
            // Visual
            g.m_bVisualEnable = JSON["VisualEnable"];
            g.m_bDrawTeam = JSON["ESP_Team"];
            g.m_bBox = JSON["bBox"];
            g.m_bFilled = JSON["bFilled"];
            g.m_bLine = JSON["bLine"];
            g.m_bSkeleton = JSON["bSkeleton"];
            g.m_bHealth = JSON["bHealth"];
            g.m_bDistance = JSON["bDistance"];
            g.m_bName = JSON["bName"];
            g.m_bWeapon = JSON["bWeapon"];
            g.m_iBoxMode = JSON["ESP_BoxType"];
            g.m_fMaxDistance = JSON["ESP_MaxDistance"];
            // Misc
            g.m_bCrosshairEnable = JSON["CrosshairEnable"];
            g.m_iCrosshairSize = JSON["CrosshairSize"];
            g.m_iCrosshairMode = JSON["CrosshairType"];
            g.m_iMaxFramerate = JSON["MaxFramerate"];
            // Color
            g.m_flGlobalAlpha = JSON["GlobalAlpha"];
            g.m_flShadowAlpha = JSON["ShadowAlpha"];

            auto col_team = JSON["Col_ESP_Team"];
            auto col_enemy = JSON["Col_ESP_Enemy"];
            auto col_target = JSON["Col_ESP_AimTarget"];
            auto col_shadow = JSON["Col_ESP_Shadow"];
            auto col_fov = JSON["Col_AimFOV"];
            auto col_crosshair = JSON["Col_Crosshair"];

            g.m_Color_ESP_Team = ImVec4(col_team["r"], col_team["g"], col_team["b"], col_team["a"]);
            g.m_Color_ESP_Enemy = ImVec4(col_enemy["r"], col_enemy["g"], col_enemy["b"], col_enemy["a"]);
            g.m_Color_ESP_Shadow = ImVec4(col_shadow["r"], col_shadow["g"], col_shadow["b"], col_shadow["a"]);
            g.m_Color_AimFOV = ImVec4(col_fov["r"], col_fov["g"], col_fov["b"], col_fov["a"]);
            g.m_Color_Crosshair = ImVec4(col_crosshair["r"], col_crosshair["g"], col_crosshair["b"], col_crosshair["a"]);
        }
        catch (const std::exception&)
        {
            file.close();
            DeleteConfig(filename);
            CreateNewConfig(filename);
        }
    }

    file.close();
}


void ConfigManager::SaveSetting(const std::string filename)
{
    std::string configPath = m_szConfigPath + "\\" + filename;
    std::ifstream file(configPath);

    if (file.good()) {
        json JSON;
        file >> JSON;

        // Keys
        JSON["MenuKey"] = g.m_dwMenuKey;
        // Visual
        JSON["VisualEnable"] = g.m_bVisualEnable;
        JSON["ESP_Team"] = g.m_bDrawTeam;
        JSON["bBox"] = g.m_bBox;
        JSON["bFilled"] = g.m_bFilled;
        JSON["bLine"] = g.m_bLine;
        JSON["bSkeleton"] = g.m_bSkeleton;
        JSON["bHealth"] = g.m_bHealth;
        JSON["bDistance"] = g.m_bDistance;
        JSON["bName"] = g.m_bName;
        JSON["bWeapon"] = g.m_bWeapon;
        JSON["ESP_BoxType"] = g.m_iBoxMode;
        JSON["ESP_MaxDistance"] = g.m_fMaxDistance;
        // Misc
        JSON["CrosshairEnable"] = g.m_bCrosshairEnable;
        JSON["CrosshairSize"] = g.m_iCrosshairSize;
        JSON["CrosshairType"] = g.m_iCrosshairMode;
        JSON["MaxFramerate"] = g.m_iMaxFramerate;
        // Color
        JSON["GlobalAlpha"] = g.m_flGlobalAlpha;
        JSON["ShadowAlpha"] = g.m_flShadowAlpha;
        
        JSON["Col_ESP_Team"] = {
            { "r", g.m_Color_ESP_Team.Value.x },
            { "g", g.m_Color_ESP_Team.Value.y },
            { "b", g.m_Color_ESP_Team.Value.z },
            { "a", g.m_Color_ESP_Team.Value.w }
        };
        JSON["Col_ESP_Enemy"] = {
            { "r", g.m_Color_ESP_Enemy.Value.x },
            { "g", g.m_Color_ESP_Enemy.Value.y },
            { "b", g.m_Color_ESP_Enemy.Value.z },
            { "a", g.m_Color_ESP_Enemy.Value.w }
        };
        JSON["Col_ESP_Shadow"] = {
            { "r", g.m_Color_ESP_Shadow.Value.x },
            { "g", g.m_Color_ESP_Shadow.Value.y },
            { "b", g.m_Color_ESP_Shadow.Value.z },
            { "a", g.m_Color_ESP_Shadow.Value.w }
        };
        JSON["Col_AimFOV"] = {
            { "r", g.m_Color_AimFOV.Value.x },
            { "g", g.m_Color_AimFOV.Value.y },
            { "b", g.m_Color_AimFOV.Value.z },
            { "a", g.m_Color_AimFOV.Value.w }
        };
        JSON["Col_Crosshair"] = {
            { "r", g.m_Color_Crosshair.Value.x },
            { "g", g.m_Color_Crosshair.Value.y },
            { "b", g.m_Color_Crosshair.Value.z },
            { "a", g.m_Color_Crosshair.Value.w }
        };

        std::ofstream outputFile(configPath, std::ios::trunc);

        if (outputFile.good()) {
            outputFile << JSON.dump(4);
            std::cout << "[ LOG ] json updated - ConfigManager::SaveSetting()" << std::endl;
        }
        else {
            std::cout << "[ LOG ] failed to update json - ConfigManager::SaveSetting()" << std::endl;
        }
    }

    file.close();
}