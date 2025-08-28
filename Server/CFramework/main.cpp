#include <winsock2.h>
#include "Cheat/CFramework.h"
#include "Framework/Overlay/Overlay.h"
#pragma comment(lib, "WinMM.lib")
#pragma comment(lib, "freetype.lib")
#pragma comment(lib, "Ws2_32.lib")


auto overlay = std::make_unique<Overlay>();
auto cheat = std::make_unique<CFramework>();

void Memory::SetBaseAddress()
{
	m_dwClientBaseAddr = GetModuleBaseAddress("client.dll");
}

bool CGameAddress::InitOffset()
{
	// PatternScan.
	const MODULEINFO moduleInfo = m.GetModuleInfo("client.dll");
	std::vector<uint8_t> bytes = m.ReadBytes((uintptr_t)moduleInfo.lpBaseOfDll, moduleInfo.SizeOfImage);

	dwGlobalVars = m.FindPattern(bytes, m.m_dwClientBaseAddr, "48 89 15 ?? ?? ?? ?? 48 89 42", 3, 7);
	printf("dwGlobalVars : 0x%llx\n", dwGlobalVars);

	dwEntityList = m.FindPattern(bytes, m.m_dwClientBaseAddr, "48 89 35 ?? ?? ?? ?? 48 85 f6", 3, 7);
	printf("dwEntityList : 0x%llx\n", dwEntityList);

	dwLocalPlayerController = m.FindPattern(bytes, m.m_dwClientBaseAddr, "48 8b 05 ?? ?? ?? ?? 41 89 be", 3, 7);
	printf("dwLocalPlayerController : 0x%llx\n", dwLocalPlayerController);

	dwViewMatrix = m.FindPattern(bytes, m.m_dwClientBaseAddr, "48 8d 0d ?? ?? ?? ?? 48 c1 e0 06", 3, 7);
	printf("dwViewMatrix : 0x%llx\n", dwViewMatrix);

	dwPlantedC4 = m.FindPattern(bytes, m.m_dwClientBaseAddr, "48 8b 15 ?? ?? ?? ?? 41 ff c0", 3, 7);
	printf("dwPlantedC4 : 0x%llx\n", dwPlantedC4);

	bytes.clear();

	return true;
}

// DEBUG時にはコンソールウィンドウを表示する
#if _DEBUG
int main()
#else 
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
#endif
{
	// プロセスに接続する
	if (!m.AttachProcess("cs2.exe", InitializeMode::PROCESS)) // 詳細は Framework/Memory/Memory.h を参照
		return 1;

	// Offset Init (Pattern scan
	if (!g_game.InitOffset())
		return 2;

	// Menu
	if (!overlay->CreateMenuWindow())
		return 3;

	// Server Init.
	WSAData data{};
	WSAStartup(MAKEWORD(2, 0), &data);

	SOCKET sock;
	sock = socket(AF_INET, SOCK_DGRAM, 0);

	sockaddr_in client{};
	client.sin_family = AF_INET;						// IPv4
	client.sin_port = htons(51977);						// Client Port
	client.sin_addr.s_addr = inet_addr("127.0.0.1");	// Client IP

	printf("[+] Server initialized!\n");

	// スレッドを作成
	std::thread([&]() { cheat->UpdateList(sock, client); }).detach(); // ESP/AIM用にプレイヤーのデータをキャッシュする

	// Sleep()の精度を向上させるが、システム全体に影響するので注意
	timeBeginPeriod(1);

	// MainThread
	overlay->OverlayLoop();

	// 終了する
	g_ApplicationActive = false;
	closesocket(sock);
	WSACleanup();
	overlay->DestroyOverlay();
	m.DetachProcess();

	// Sleep()精度向上の解除
	timeEndPeriod(1);

	return 0;
}

/*

	WSAData data{};
	WSAStartup(MAKEWORD(2, 0), &data);

	// ソケットの作成
	SOCKET sock;
	sock = socket(AF_INET, SOCK_DGRAM, 0);

	// 宛先アドレスの設定
	sockaddr_in client{};
	client.sin_family = AF_INET;						// IPv4
	client.sin_port = htons(51977);						// Client Port
	client.sin_addr.s_addr = inet_addr("127.0.0.1");	// Client IP

	// ソケットと対象アドレスをバインド
	bind(sock, (sockaddr*)&client, sizeof(client));

	...

	// Send packet
	// LZ4_compress_default() 動いたらやる
	sendto(socketCopy, reinterpret_cast<char*>(&p), sizeof(p), 0, (sockaddr*)&sockAddrCopy, sizeof(sockAddrCopy));
*/