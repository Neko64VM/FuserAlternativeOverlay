#include "CFramework.h"

// ImGui::Combo/ImGui::List等で使う文字列群
const char* AimBoneList[] = { "Head", "Neck", "Chest", "Spine" };
const char* AimKeyModeList[] = { "None Key", "and", "or" };
const char* BoxTypeList[] = { "Simple", "Cornered" };
const char* CrosshairList[] = { "Cross", "Circle" };
//std::vector<const char*> MenuStringList = { "AimBot", "Visual", "Misc", "Setting" };
//std::vector<const char*> MenuIconList = { ICON_FA_CROSSHAIRS, ICON_FA_EYE, ICON_FA_BARS, ICON_FA_GEAR };
std::vector<const char*> MenuStringList = { "Visual", "Misc", "Setting" };
std::vector<const char*> MenuIconList = {  ICON_FA_EYE, ICON_FA_BARS, ICON_FA_GEAR };

// Menu, Config
int Index = 0;
int BindingID = 0;
int FileNum = 0;
bool bDeleteFlag = false;
bool bGenerateFlag = false;
char fileName[12]{};

// チートのメニュー
void CFramework::RenderMenu()
{
    // Setup
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    //ImGui::SetNextWindowBgAlpha(0.975f);
    ImGui::SetNextWindowSize(ImVec2(725.f, 450.f));
    ImGui::Begin("Counter-Strike 2 [ EXTERNAL ]", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

    //---// Clild 0 //-----------------------------------//
    ImGui::BeginChild("##SelectChild", ImVec2(150.f, ImGui::GetContentRegionAvail().y), false);

    ImGui::SetCursorPosY(25.f);

    ImGui::PushFont(icon);

    for (int i = 0; i < MenuIconList.size(); i++) {
        if (ImGui::CustomButton(MenuIconList[i], MenuStringList[i], ImVec2(ImGui::GetContentRegionAvail().x, 35.f), Index == i ? true : false))
            Index = i;
    }

    ImGui::PopFont();

    ImGui::EndChild();
    //---// Clild 0 End //-------------------------------//

    ImGui::SameLine();

    //---// Clild 1 //-----------------------------------//
    ImGui::BeginChild("##MainChild", ImVec2(ImGui::GetContentRegionAvail()), false);

    //---// Left //--------------------------------------//
    ImGui::BeginChild("##LeftChild", ImVec2(ImGui::GetContentRegionAvail().x / 2.f - (style.WindowPadding.x * 2), ImGui::GetContentRegionAvail().y), false);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.1f, 0.1f, 0.1f, 1.f));

    switch (Index)
    {
        break;
    case 0: // visual
        ImGui::BeginChild("##C010", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y / 3.f), true);
        ImGui::Text("Visual");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::Checkbox("ESP", &g.m_bVisualEnable);
        ImGui::Checkbox("Radar", &g.m_bRadarEnable);
        ImGui::Checkbox("Team ESP", &g.m_bDrawTeam);

        ImGui::EndChild();
        ImGui::BeginChild("##C011", ImVec2(ImGui::GetContentRegionAvail()), true);

        ImGui::Text("ESP Options");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::Checkbox("Box", &g.m_bBox);
        ImGui::Checkbox("BoxFilled", &g.m_bFilled);
        ImGui::Checkbox("Line", &g.m_bLine);
        //ImGui::Checkbox("Skeleton", &g.m_bSkeleton);
        ImGui::Checkbox("HealthBar", &g.m_bHealth);
        ImGui::Checkbox("Name", &g.m_bName);
        ImGui::Checkbox("Distance", &g.m_bDistance);
        ImGui::Checkbox("Weapon", &g.m_bWeapon);

        ImGui::EndChild();
        break;
    case 1:
        /*
        ImGui::BeginChild("##C020", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y / 2.5f), true);

        ImGui::Checkbox("BunnyHop", &g.g_bHop);
        ImGui::Checkbox("RCS", &g.g_RCS);

        ImGui::EndChild();
        ImGui::BeginChild("##C021", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y / 2.f), true);

        ImGui::Text("RCS");
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::Checkbox("RCS", &g.g_RCS);
        ImGui::CustomSliderFloat("Scale", "##RCS_Scale", &g.g_RCS_Scale, 0.f, 1.f, "%.2f");

        ImGui::EndChild();
        */
        break;
    case 2: // system
        ImGui::BeginChild("##C030", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y / 1.75f), true);

        ImGui::Text("System");
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::Checkbox("Crosshair", &g.m_bCrosshairEnable);

        ImGui::NewLine();

        ImGui::CustomSliderInt("MaxFramerate", "##MaxFrame", &g.m_iMaxFramerate, 30, 500);

        ImGui::EndChild();
        ImGui::BeginChild("##C031", ImVec2(ImGui::GetContentRegionAvail()), true);

        ImGui::Text("Crosshair");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::Checkbox("Crosshair", &g.m_bCrosshairEnable);
        ImGui::CustomSliderInt("CrosshairSize", "##SizeCH", &g.m_iCrosshairSize, 1, 10);
        ImGui::ColorEdit4("Color##C", &g.m_Color_Crosshair.Value.x);
        ImGui::Combo("Mode##C", &g.m_iCrosshairMode, CrosshairList, IM_ARRAYSIZE(CrosshairList));

        ImGui::EndChild();
        break;
    default:
        break;
    }

    ImGui::PopStyleColor();

    ImGui::EndChild();
    //---------------------------------------------------//

    ImGui::SameLine();

    //---// Right //--------------------------------------//
    ImGui::BeginChild("##RightChild", ImVec2(ImGui::GetContentRegionAvail()), false);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.1f, 0.1f, 0.1f, 1.f));

    switch (Index)
    {
    case 0: // visual
        ImGui::BeginChild("##C110", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y / 2.75f), true);

        ImGui::Text("ESP Setting");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::CustomSliderFloat("Radar scale", "##R_SCALE", &g.m_fRadarScale, 1.f, 20.f);
        ImGui::CustomSliderInt("Distance", "##Distance", &g.m_fMaxDistance, 10, 100);

        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::Combo("BoxMode", &g.m_iBoxMode, BoxTypeList, IM_ARRAYSIZE(BoxTypeList));

        ImGui::EndChild();
        ImGui::BeginChild("##C111", ImVec2(ImGui::GetContentRegionAvail()), true);

        ImGui::Text("ESP Colors");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::ColorEdit3("Enemy", &g.m_Color_ESP_Enemy.Value.x);
        ImGui::ColorEdit3("Team", &g.m_Color_ESP_Team.Value.x);
        ImGui::ColorEdit3("Shadow", &g.m_Color_ESP_Shadow.Value.x, ImGuiColorEditFlags_DisplayRGB);

        ImGui::NewLine();

        ImGui::SeparatorText("Alpha");
        ImGui::CustomSliderFloat("Global", "##GlobalA", &g.m_flGlobalAlpha, 0.3f, 1.0f, "%.2f");
        ImGui::CustomSliderFloat("Shadow", "##ShadowA", &g.m_flShadowAlpha, 0.1f, 0.3f, "%.2f");

        ImGui::EndChild();
        break;
    case 2: // misc
        ImGui::BeginChild("##120", ImVec2(ImGui::GetContentRegionAvail()), true);

        

        ImGui::EndChild();
        break;
    case 3: // system
    {
        ImGui::BeginChild("##130", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y / 1.25f), true);

        ImGui::Text("Config");
        ImGui::Separator();
        ImGui::Spacing();

        // 設定ファイルのリストを作成
        auto vec = config.GetFileList();
        const char** FileList = new const char* [vec.size()];

        for (size_t j = 0; j < vec.size(); j++)
            FileList[j] = vec[j].c_str();

        if (!bGenerateFlag)
        {
            ImGui::InputText("NewFileName", fileName, IM_ARRAYSIZE(fileName));

            if (ImGui::Button("Generate", ImVec2(ImGui::GetContentRegionAvail().x / 2.f, 20.f)) || utils::IsKeyDown(VK_RETURN))
            {
                if (strlen(fileName) > 2) {
                    std::thread([&]() { config.CreateNewConfig(fileName); }).join();
                }

                bGenerateFlag = false;
                ZeroMemory(fileName, sizeof(fileName));
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(ImGui::GetContentRegionAvail().x, 20.f)))
            {
                bGenerateFlag = false;
                ZeroMemory(fileName, sizeof(fileName));
            }
        }

        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
        ImGui::ListBox("##List", &FileNum, FileList, vec.size());

        if (!bGenerateFlag && !bDeleteFlag)
        {
            // Button
            if (ImGui::Button("Save", ImVec2(ImGui::GetContentRegionAvail().x / 3.f - 4.f, 20.f))) {
                std::thread([&]() { config.SaveSetting(FileList[FileNum]); }).join();
            }
            ImGui::SameLine();
            if (ImGui::Button("Load", ImVec2(ImGui::GetContentRegionAvail().x / 2.f - 4.f, 20.f)) && vec.size() != 0) {
                std::thread([&]() { config.LoadSetting(FileList[FileNum]); }).join();
            }
            ImGui::SameLine();
            if (ImGui::Button("Delete", ImVec2(ImGui::GetContentRegionAvail().x, 20.f)) && vec.size() != 0) {
                bDeleteFlag = true;
            }
        }

        if (bDeleteFlag)
        {
            ImGui::Text("Delete this file?");

            if (ImGui::Button("OK", ImVec2(90.f, 20.f))) {
                std::thread([&]() { config.DeleteConfig(FileList[FileNum]); }).join();
                bDeleteFlag = false;
            }

            ImGui::SameLine();

            if (ImGui::Button("Cancel", ImVec2(90.f, 20.f)))
                bDeleteFlag = false;
        }

        delete[] FileList;

        ImGui::EndChild();
        ImGui::BeginChild("##131", ImVec2(ImGui::GetContentRegionAvail()), true);

        ImGui::Text("Exit");
        ImGui::Separator();
        ImGui::Spacing();
        if (ImGui::Button("Exit", ImVec2(ImGui::GetContentRegionAvail().x, 30.f)))
            g_ApplicationActive = false;

        ImGui::EndChild();
    }   break;
    default:
        break;
    }

    ImGui::PopStyleColor();

    ImGui::EndChild();
    ImGui::EndChild();
    //---------------------------------------------------//

    ImGui::End();
}