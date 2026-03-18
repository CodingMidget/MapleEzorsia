# Ezorsia Project Documentation

This document provides an overview of the Ezorsia project structure and its available functions.

## Project Overview
Ezorsia is a MapleStory client-side modification DLL. It handles memory patching, resolution updates, Discord Rich Presence, and other client enhancements.

## Maintenance Instructions
> [!IMPORTANT]
> **Always update this .md file upon changes.**
> If any changes are made to a feature, store the old version in the **Legacy Features** section at the bottom, indicate it is legacy, and write the updated feature in its respective category.
> Always make sure any `#include` used in the project are present and available.
>
> **Importing features from other sources:**
> - Verify the existence of the functions used as well as their validity.
> - Any variable declaration should be accounted for and placed in the same file (even if it was placed in a different file in the source project).
> - Before creating any functions, check if there is already a function that does the same thing.

---

## Components and Functions

### Client (`Client.cpp` / `Client.h`)
Main logic for client-side patches and resolution management.
- `static void ApplyMods()`: Applies various client-side patches, including scroll wheel fixes, hair range fixes, and windowed mode enforcement.
- `static void EnableNewIGCipher()`: Enables a new cipher for network traffic by patching the client's memory.
- `static void PatchIP(const std::string& ip)`: Hardcodes the client to connect to a specific IP address by patching memory at `0x006FE084`, `0x006FE094`, and `0x006FE0A4`. This requires the destination IP address string.
- `static void UpdateResolution()`: Performs extensive memory patching to adjust the game's UI and internal dimensions to the configured resolution.
- `static void UpdateLogin()`: (Declared in header, updates login-related logic).

### Memory (`Memory.cpp` / `Memory.h`)
Core abstraction layer for performing safe memory operations.
- `static bool SetHook(bool attach, void** ptrTarget, void* ptrDetour)`: Wraps Detours to attach or detach a hook.
- `static void FillBytes(DWORD dwOriginAddress, unsigned char ucValue, int nCount)`: Fills a memory range with a specific byte value.
- `static void WriteString(DWORD dwOriginAddress, const char* sContent, size_t nSize)`: Writes a string to memory.
- `static void WriteByte(DWORD dwOriginAddress, unsigned char ucValue)`: Writes a single byte to memory.
- `static void WriteShort(DWORD dwOriginAddress, unsigned short usValue)`: Writes a short (2 bytes) to memory.
- `static void WriteInt(DWORD dwOriginAddress, unsigned int dwValue)`: Writes an integer (4 bytes) to memory.
- `static void WriteMemory(DWORD dwOriginAddress, const void* src, size_t nSize)`: Copies arbitrary data to a memory location.
- `static void WriteByteArray(DWORD dwOriginAddress, std::initializer_list<unsigned char> bytes)`: Writes an array of bytes to memory.
- `static void CodeCave(void* ptrCodeCave, DWORD dwOriginAddress, int nNOPCount)`: Creates a jump to a code cave at the specified address.

### Cash Shop (`CashShop.cpp` / `CashShop.h`)
Handles resolution-specific updates for the Cash Shop interface.
- `static void UpdateResolution(int game_width, int game_height)`: Patches various offsets and values to ensure the Cash Shop renders correctly at custom resolutions.

### Login Field (`LoginField.cpp` / `LoginField.h`)
Handles resolution-specific updates for the login screen.
- `static void UpdateResolution()`: Adjusts the positions of login dialogs, buttons, and input fields.

### Discord (`Discord.cpp` / `Discord.h`)
Implements Discord Rich Presence.
- `static void StartThread()`: Launches the Discord initialization and update loop in a separate thread.
- `static void Login()`: Initializes the Discord RPC and enters a loop to periodically update the presence.
- `static void Update()`: Updates the Discord rich presence data (status, images, etc.).

### NMCO (`NMCO.cpp` / `NMCO.h`)
Handles hooks for the `nmconew2.dll` library.
- `static void CreateHook()`: Loads `nmconew2.dll` and retrieves addresses for its exported functions.
- `NMCO_CallNMFunc`, `NMCO_CallNMFunc2`, `NMCO_MemoryFree`: Exported functions that proxy calls to the original library.
6: 
### BossHP (`BossHP/BossHP.cpp` / `BossHP/BossHP.h`)
Handles the display of Boss HP as a percentage overlapping the mini-map.
- `static void Hook()`: Initializes all BossHP-related hooks (Update, ShowMobHPTag, FieldInit/Dispose).
- `static void HookInternal()`: Internal helper to set up multiple hooks.
- `static void HookUpdate()`: Hooks `CUserLocal::Update` to draw the HP percentage.
- `static void HookShowMobHPTag()`: Hooks `CField::ShowMobHpTag` to capture current Boss HP data.
- `static void DrawBossHpNumber(int nHP, int nMaxHP)`: Calculates the HP percentage.

### ExpandTeleportRock (`ExpandTeleportRock/CMapTransferExpand.cpp` / `ExpandTeleportRock/CMapTransferExpand.h`)
Expands the Teleport Rock map list limits (Teleport Rock: 50, VIP Teleport Rock: 100).
- `static void Expand()`: Entry point to apply all memory patches for expansion.
- `Position_` functions: Naked functions used as code caves for various client-side logic redirection.

### BodyRelMove (`BodyRelMove.cpp` / `BodyRelMove.h`)
Corrects character alignment when sitting on chairs.
- `static void Hook()`: Initializes hooks for `CUser::Update`, `CAvatar::PrepareActionLayer`, and `CUser::SetActivePortableChair`.
- Handles reading the `bodyRelMove` property from chair item data to apply the correct X/Y offsets.

### Expanded UI (`Client.cpp` / `Client.h`)
Handles visual and layout expansions for the game UI.
- `static void ExpandedUI()`: Applies memory patches to expand the Stat and Skill windows. This includes removing the Stat window 'X' button, relocating 'Detail' and 'AP Up' buttons, and extending the Skill window rendering area for custom WZ content.

### QuickSlot Expansion (`Client.cpp` / `Client.h`)
Expands the quickslot bar from 8 to 26 slots, including key mapping, cooldown display, drag-and-drop support, and initialization/restore logic.
- `static void QuickSlot()`: Applies memory patches to triple the quickslot slot count. Patches cover:
    - Drawing the extra quickslot bar area, hotkeys, and cooldowns.
    - Redirecting key mapping arrays (`Array_aDefaultQKM_0`) for 26-slot support.
    - Expanding `CompareValidateFuncKeyMappedInfo`, `Draw`, `OnMouseMove`, `GetPosByIndex`, `GetShortCutIndexByPos`, `DrawSkillCooltime` via patched offsets.
    - Updating `CDraggableMenu`, `CUIKeyConfig`, `CQuickslotKeyMappedMan` buffer sizes.
    - 5 code caves: `Restore_Array_Expanded`, `CompareValidateFuncKeyMappedInfo_cave`, `sub_9FA0CB_cave`, `sDefaultQuickslotKeyMap_cave`, `DefaultQuickslotKeyMap_cave`.
- Data arrays: `Array_ptShortKeyPos` (positions), `Array_aDefaultQKM_0` (default mappings), `Array_Expanded` (expanded info), `cooldown_Array` (FF-filled for cooldowns).

### Hooks (`Hooks.h`)
Contains standalone hook implementations and utility functions.
- `static void GetMonitorDimensions(int& width, int& height)`: Retrieves the desktop's width and height.
- `static void HookGetModuleFileName()`: Hooks `GetModuleFileNameW` to fix issues with module path retrieval.
- `static void HookCreateWindowExA()`: Hooks `CreateWindowExA` to customize the game window (name, style, centering).

### Logger (`Logger.cpp` / `Logger.h`)
Basic logging utility for debugging.
- `static void CreateConsole()`: Allocates a console for log output.
- `static void Info(const char* message, ...)`: Logs an informational message with a timestamp.
- `static void Warn(const char* message, ...)`: Logs a warning message with a timestamp.

### Entry Point (`dllmain.cpp`)
- `BOOL APIENTRY DllMain(...)`: The DLL entry point. Coordinates configuration loading (via `config.ini`), console creation, hooking, and logic initialization.

---

- **Key Address**: `0x008C3304 + 1` (Display/Logic cap)
- **Key Address**: `0x00AFE8A0` (Raw damage cap)

---

## Quality of Life (QoL) Features
A massive collection of patches to improve game feel, remove restrictions, and enhance class balance.

### General Improvements
- **Simultaneous Move & Attack**: Players can move while performing most attacks.
- **Speed Caps**: Standard and Mount speed caps increased to 900.
- **Ladder/Rope Speed**: Climbing speed increased to 8.0.
- **Jump Attack**: Enabled for Mages and Ranged classes.
- **Restrictions Removed**: 
    - No Delay/Tubi patches.
    - PIC/Password length and typed input allowed.
    - Cash Items can be put in Storage, Dropped, or Traded.
    - "You must catch your breath" and "Too much chatting" messages removed.
    - Maker craft time set to near-instant.
    - Gender checks on gear removed.

### Class-Specific QoL
- **Aran**: 5s Combo uptime, UI moved to screen edge, no damage falloff.
- **Warrior**: Multipliers for Axe/BW equalized, PowerGuard enhanced, Rush air-castable/no-target/no-cooldown.
- **Thief**: Assaulter no target, Boomerang Step air-castable, Pots in Darksight, Assassinate airborne.
- **Mage**: Mid-air teleport, Big Bang/Piercing charge removed, Chain Lightning range/bounce fixes.
- **Pirate**: Battleship speed/climb speed buffed, Recoil Shot cooldown reduced.
- **Archer**: Snipe damage logic and mob display improved.

### UI & Aesthetics
- **World Map**: Automatically centered based on game resolution.
- **Mu Lung Dojo**: Timer and UI elements repositioned for clarity.
- **5th Job**: Custom job names (e.g., Supreme Warlord, Radiant Aegis) implemented via `GetJobName` hook.
- **Hair/Face**: ID caps removed to allow custom hairstyles and faces.

### Custom Skills
- **Purpose**: Enables the client to process and animate custom skill IDs that are not part of the standard v83 protocol.
- **Key Functions**:
    - `isSkillIDMatched(int nSkillID)`: Checks if a skill ID is a custom one.
    - `CUserLocal__DoActiveSkill_t`: Hook that intercepts skill execution to apply custom logic.
    - `doActiveSkills`: Code cave that routes custom skills to the correct animation/behavior handling.

### Existing Skills
- **Purpose**: Modifies existing v83 skills to add multi-mob functionality and range adjustments.
- **Key Features**:
    - **Multi-mob Spells**: Fire Arrow, Poison Breath, Magic Claw, Holy Ray, Paralyze, Angel Ray, and Cold Beam are modified to hit more targets.
    - **LT/RB Handling**: Custom range and area-of-effect adjustments for various skills via hooks and code caves (`is_attack_area_set_by_data`, `LtRb_Eval`).

---

## Legacy Features
### ExpandTeleportRock (Previous Sizes)
- Teleport Rock: 10, VIP Teleport Rock: 20 (Original)
- Teleport Rock: 20, VIP Teleport Rock: 40 (Legacy - 2026-03-15)
- Teleport Rock: 250, VIP Teleport Rock: 500 (Legacy - 2026-03-15)
- *Changed to 50/100 on 2026-03-15.*
