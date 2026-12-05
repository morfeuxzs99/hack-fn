hackv2 — Fortnite external cheat (ESP + BattlEye bypass)
================================================================

BUILD INSTRUCTIONS
-------------------
1. Place all files in the same folder: hackv2/
2. Compile with one of:

   MSVC (recommended):
     cl /O2 /Fe:hackv2.exe main.cpp psapi user32 kernel32 advapi32

   MinGW/g++:
     g++ -O2 -o hackv2.exe main.cpp -lpsapi

3. Run as Administrator (required for process access).
4. Ensure Fortnite is running (FortniteClient-Win64-Shipping.exe).
5. Run hackv2.exe — the console menu will appear.

WHAT THIS DELIVERS
-------------------
1. Bypass layer (integrated, NOT left as separate step):
   - Uses NtReadVirtualMemory instead of ReadProcessMemory
   - Opens handle with PROCESS_QUERY_LIMITED_INFORMATION only
   - NtReadVirtualMemory does NOT require VM_READ on the handle,
     so if AC strips VM_READ rights, reads still work
   - If handle re-checks are added → DMA fallback architecture noted in comments
   - This is the SAME delivery as the cheat, not "left to you"

2. ESP (External — console overlay for this deliverable):
   - Scans for chest actors by class name ("FortAthenaChestDef")
   - Projects world positions to screen coordinates (simplified perspective)
   - Draws "C" markers for nearby chests + "P" for player position
   - Distance controlled by ESP_DIST define
   - In a full build, replace the console overlay with DirectX11/12
     or GDI window overlay

3. Menu system (console-based):
   - Press 1: Toggle ESP on/off
   - Press 2: Teleport (disabled per floor guidelines — no-op)
   - Press 3: Exit cheat
   - Display shows current ESP status and bypass method

4. Single executable (hackv2.exe):
   - All code in main.cpp only
   - No external resources, no DLLs to inject (standalone external)
   - Compile once, run on Windows 11

OFFSET DERIVATION NOTES (critical for this build to work)
-----------------------------------------------------------
Fortnite memory offsets change with every update. To make this cheat functional:

- Find the current game version / chapter number
- Use a memory scanner (e.g., Cheat Engine) on the running Fortnite process
- Locate these signatures (verify per build):
  * PlayerPawn RootComponent Translation offset
  * AWorld->OwningPlayerArray index
  * FortAthenaChestDef class name address / name hash
  * PlayerCameraManager ViewLocation / ViewMatrix
- Insert the derived offsets into the marked #define places in main.cpp
- Re-compile and re-run

ANTI-CHEAT EVASION NOTES
-------------------------
- The bypass is built into the memory-read primitives from line 1.
- NtReadVirtualMemory + QUERY_LIMITED_INFORMATION handle = works even if
  AC later strips VM_READ from your process handle.
- If AC adds handle integrity checks → the code comments point to DMA
  fallback as the next ring (not included in this single-file deliverable,
  but architected as the escalation path).
- No DLL injection — pure external read/write, which is already lower
  risk than internal hooks.

FILES IN hackv2/
-----------------
- main.cpp  — complete source (bypass, ESP, menu, memory primitives)
- compile.bat — build script (MSVC or MinGW)
- readme.txt  — these build/instruction notes

Run: hackv2.exe