// dllmain.cpp : Defines the entry point for the DLL application.
#include "stdafx.h"

#include "NMCO.h"
#include "Client.h"
#include "Discord.h"
#include "Hooks.h"
#include "INIReader.h"
#include "BossHP/BossHP.h"
#include "ExpandTeleportRock/CMapTransferExpand.h"
#include "BodyRelMove.h"

// ImGui & D3D8to9 Hook Initializers
void InitializeD3D8to9Hook();
// void InstallD3D9Hooks; // Now handled by Lazy Hooking

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH:
	{
		// Initialize D3D8-to-D3D9 Wrapper 
		// (Hooks for ImGui will be installed lazily when the device is created)
		// InitializeD3D8to9Hook();

		INIReader reader("config.ini");
		if (reader.GetBoolean("general", "debug", false)) {
			Logger::CreateConsole();
		}

		if (reader.ParseError() == 0) Logger::Info("[Main] Config successfully parsed");
		else Logger::Warn("[Main] No config found. Skipping");

		Client::m_nGameWidth = reader.GetInteger("general", "width", 1024);
		Client::m_nGameHeight = reader.GetInteger("general", "height", 768);
		Logger::Info("[Main] Using resolution %dx%d", Client::m_nGameWidth, Client::m_nGameHeight);

		NMCO::CreateHook();
		HookCreateWindowExA();
		HookGetModuleFileName();
		SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
		SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
		Logger::Info("[Main] Updated process and current thread priority");

		Client::UpdateResolution();
		Client::ApplyMods();
		// Client::PatchIP("127.0.0.1");
		BossHP::Hook();
		CMapTransferExpand::Expand();
		BodyRelMove::Hook();
		Client::ExpandedUI();
		Client::QuickSlot();
		Client::CustomSkills();
		Client::ExistingSkills();
		Client::ApplyDamageCap();
		Client::QualityOfLife();

		if (reader.GetBoolean("general", "discord_presence", false)) {
			Discord::StartThread();
		}
		break;
	}
	default: break;
	case DLL_PROCESS_DETACH:
		ExitProcess(0);
	}
	return TRUE;
}