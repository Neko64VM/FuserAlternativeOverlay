#pragma pack(pop)
#include "CFramework.h"

int frameId{ 0 };
constexpr int ReadCount{ 32 };

struct packet_t
{
    uint32_t frameId;
    Vector2 windowSize;
    Matrix ViewMatrix;
    CEntity LocalPlayer;
    CEntity EntityList[ReadCount];
};

void CFramework::UpdateList(const SOCKET& socket, const sockaddr_in& client)
{
    SOCKET socketCopy = socket;
    sockaddr_in sockAddrCopy = client;

    while (g_ApplicationActive)
    {
        bool bRenderFlag = true;

        packet_t p = packet_t();

        // Get EntityList
        uintptr_t pEntityList = m.Read<uintptr_t>(m.m_dwClientBaseAddr + g_game.dwEntityList);

        if (pEntityList == NULL)
            bRenderFlag = false;

        CEntity Local = CEntity();
        Local.m_address = m.Read<uintptr_t>(m.m_dwClientBaseAddr + g_game.dwLocalPlayerController);

        if (!Local.IsAlive())
            bRenderFlag = false;

        if (!Local.UpdateStaticData(pEntityList) || !Local.Update())
            bRenderFlag = false;

        // Skip frame
        if (!bRenderFlag) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }
        
        for (int i = 0; i < ReadCount; i++)
        {
            uintptr_t entity_entry = m.Read<uintptr_t>(pEntityList + (0x8 * (i & 0x7FFF) >> 9) + 0x10);

            if (entity_entry == NULL)
                continue;
            else if (entity_entry == Local.m_address)
                continue;

            CEntity player = CEntity();
            player.m_address = m.Read<uintptr_t>(entity_entry + 120 * (i & 0x1FF));

            if (!player.IsAlive())
                continue;

            // player check
            if (!player.GetEntityClassName().compare("cs_player_controller"))
            {
                // some checks
                if (!player.UpdateStaticData(pEntityList) || !player.Update())
                    continue;

                p.EntityList[i] = player;
            }
        }

        p.frameId = frameId;
        p.windowSize = Vector2(1920, 1080);
        p.ViewMatrix = m.Read<Matrix>(m.m_dwClientBaseAddr + g_game.dwViewMatrix);
        p.LocalPlayer = Local;

        // Send packet
        // LZ4_compress_default()
        sendto(socketCopy, reinterpret_cast<char*>(&p), sizeof(p), 0, (sockaddr*)&sockAddrCopy, sizeof(sockAddrCopy));

        std::this_thread::sleep_for(std::chrono::milliseconds(4));
    }

    closesocket(socketCopy);
}