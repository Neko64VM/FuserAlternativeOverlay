#pragma once
#include "../ImGui/imgui.h"
#include "../ImGui/imgui_impl_win32.h"
#include "../ImGui/imgui_impl_dx11.h"
#include "../ImGui/imgui_freetype.h"
#include <dwmapi.h>
#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")

class Overlay
{
private:
	// オーバーレイに登録する情報
	WNDCLASSA wc{};
	HWND m_hWnd;
	char m_szTitle[32]{ "Neko Client" };
	char m_szClass[32]{ "WND_CLS"};

	// ターゲットウィンドウに関する情報
	char m_TargetTitle[128]{};
	RECT m_GameRect{};
public:
	bool CreateMenuWindow();
	void OverlayLoop();
	void DestroyOverlay();
};