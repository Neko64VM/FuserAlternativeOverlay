#include "Overlay.h"

bool Overlay::InitOverlay(const char* targetName)
{
    m_targetHwnd = FindWindowA(nullptr, targetName);

    return CreateOverlay();
}

void Overlay::OverlayManager()
{
    HWND hWnd = FindWindowA(nullptr, "Counter-Strike 2"); // window check
    if (!hWnd) {
        g_ApplicationActive = false;
        return;
    }

    // オーバーレイをゲームの上に配置
    HWND ProcessHwnd = GetWindow(hWnd, GW_HWNDPREV);
    SetWindowPos(m_hWnd, ProcessHwnd, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

    // ShowMenu Toggle
    static bool menu = false;

    if (utils::IsKeyDown(g.m_dwMenuKey) && !menu) {
        g.m_bShowMenu = !g.m_bShowMenu;
        menu = true;
    }
    else if (!utils::IsKeyDown(g.m_dwMenuKey) && menu) {
        menu = false;
    }

    // window style changer
    HWND hForegroundWindow = GetForegroundWindow();
    LONG TmpLong = GetWindowLong(hForegroundWindow, GWL_EXSTYLE);

    if (hForegroundWindow != m_hWnd && g.m_bShowMenu) {
        SetWindowLong(m_hWnd, GWL_EXSTYLE, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST);
    }
    else if (hForegroundWindow == m_hWnd && !g.m_bShowMenu) {
        SetWindowLong(m_hWnd, GWL_EXSTYLE, WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST);
    }

    // サイズを取得
    RECT TmpRect{};
    POINT TmpPoint{};
    GetClientRect(hWnd, &TmpRect);
    ClientToScreen(hWnd, &TmpPoint);

    // Window Resizer
    if (TmpRect.right != g.m_iWidth || TmpRect.bottom != g.m_iHeigh || TmpPoint.x != g.m_vPoint.x || TmpPoint.y != g.m_vPoint.y)
    {
        g.m_iWidth = TmpRect.right;
        g.m_iHeigh = TmpRect.bottom;
        SetWindowPos(m_hWnd, nullptr, TmpPoint.x, TmpPoint.y, g.m_iWidth, g.m_iHeigh, SWP_NOREDRAW);
    }
}
