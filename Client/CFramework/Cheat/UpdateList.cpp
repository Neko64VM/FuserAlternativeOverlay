#include <WS2tcpip.h>
#include "CFramework.h"

void CFramework::UpdateList(const SOCKET& socket)
{
    SOCKET socketCopy = socket;

    while (g_ApplicationActive)
    {
        // éÛêM
        packet_t temp;
        int recivedBytes = 0;
        sockaddr_in fromAddr{};
        socklen_t fromLen = sizeof(fromAddr);
        recivedBytes = recvfrom(socketCopy, reinterpret_cast<char*>(&temp), sizeof(packet_t), 0, (sockaddr*)&fromAddr, &fromLen);

        std::lock_guard<std::mutex> lock(mtx);
        latestData = temp;
    }

    closesocket(socketCopy);
}