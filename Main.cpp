#include "Core/Driver/driver.hpp"
#include "Core/Memory/Memory.h"
#include "Core/Process/Process.h"
#include "Core/Logger/BaseLog.h"
#include "Game/Data/Config.h"
#include "Game/Data/Offsets.h"
#include "Game/Data/Settings.h"
#include "Game/Core/Decryption/Decryption.h"
#include "Game/Loops/Entities.h"
#include "Overlay/Overlay.h"
#include "Overlay/Menu/MenuThread.h"
#include <Windows.h>
#include <cstdio>
#include <intrin.h>
#include <iostream>
#include <thread>

static HWND wait_for_discord_overlay() {
  const char* kClass = "Chrome_WidgetWin_1";
  const char* kTitle = "Discord Overlay";
  HWND h = FindWindowA(kClass, kTitle);
  if (h) return h;
  std::cout << "Waiting for Discord overlay window. Open Discord and enable in-game overlay...\n";
  for (int i = 0; i < 120 && !h; ++i) {
    Sleep(500);
    h = FindWindowA(kClass, kTitle);
  }
  return h;
}

static bool is_admin()
{
	BOOL elevated = FALSE;
	HANDLE token = nullptr;
	if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
	{
		TOKEN_ELEVATION te{};
		DWORD sz = sizeof(te);
		if (GetTokenInformation(token, TokenElevation, &te, sizeof(te), &sz))
			elevated = te.TokenIsElevated;
		CloseHandle(token);
	}
	return elevated == TRUE;
}

int main() {
  AllocConsole();
  FILE* fDummy = nullptr;
  freopen_s(&fDummy, "CONIN$", "r", stdin);
  freopen_s(&fDummy, "CONOUT$", "w", stderr);
  freopen_s(&fDummy, "CONOUT$", "w", stdout);

  BaseLog("[*] Hello From Hypervisor Mode!\n");
  SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS);

  Config::Load();

  if (!is_admin())
  {
    BaseLog("[-] Run as administrator.\n");
    Sleep(5000);
    return 1;
  }

  // Initialize hypervisor interface
  if (!Kernel->connect_driver()) {
    BaseLog("[-] Hypervisor not present (or own_cr3/mm_pfn_db resolve failed)\n");
    Sleep(5000);
    return 1;
  }
  BaseLog("[+] Hypervisor attached (own_cr3=0x%llX)\n", (unsigned long long)hvre::own_cr3);

  BaseLog("[*] Connecting to Fortnite...\n");
  int attempts = 0;
  while (!Kernel->get_process_id(L"FortniteClient-Win64-Shipping.exe")) {
    if (++attempts % 10 == 1)
      BaseLog("[~] (launch Fortnite, still waiting on the process...)\n");
    Sleep(500);
  }
  BaseLog("[+] connected to Fortnite\n");

  Sleep(5000);

  BaseLog("[*] resolving proc info...\n");
  Process::process_id = Kernel->g_process_id;
  Process::base_address = Kernel->g_process_base;
  BaseLog("[+] PID=%d  base=0x%llX\n", Process::process_id, (unsigned long long)Process::base_address);
  {
    uint16_t mz = Memory::Read<uint16_t>(Process::base_address);
    if (mz == 0x5A4D) {
      BaseLog("[+] base address valid [MZ OK]\n");
    } else {
      BaseLog("[-] base address invalid [NOT A PE]\n");
    }

    uint64_t rawUWorld = Memory::Read<uint64_t>(Process::base_address + offsets::core::UWORLD);
    uint64_t decrypted = Decryption::DecryptUWorld(rawUWorld);
    BaseLog("[~] rawUWorld=0x%016llX  decrypted=0x%016llX\n",
           (unsigned long long)rawUWorld, (unsigned long long)decrypted);
  }

  Settings::WindowHandle = wait_for_discord_overlay();
  if (!Settings::WindowHandle) {
    BaseLog("[-] Discord overlay window never appeared. Exiting.\n");
    Sleep(3000);
    return 0;
  }

  std::thread([]() {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    while (true) {
      actor_loop();
      Sleep(2000);
    }
  }).detach();

  GameLoops::start_game_threads();
  MenuThread::StartMenuThread();
  Overlay::initialize();
  GameLoops::stop_game_threads();
  MenuThread::StopMenuThread();

  return 0;
}
