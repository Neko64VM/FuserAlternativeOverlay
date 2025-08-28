#pragma once
#include "../Framework/ImGui/imgui.h"
#include "../Framework/ImGui/imgui_impl_win32.h"
#include "../Framework/ImGui/imgui_impl_dx11.h"
#include "../Framework/ImGui/Fonts/fa.h"
#include "../Framework/ImGui/Fonts/IconsFontAwesome6.h"
#include "../Framework/ImGui/Custom.h"
#include "SDK/CEntity/CEntity.h"
#include <mutex>
#pragma comment(lib, "freetype.lib")

extern std::atomic<bool> g_ApplicationActive;

class CFramework
{
public:
    bool Init();
    void UpdateList(const SOCKET& socket, const sockaddr_in& client);
	void RenderMenu();
};