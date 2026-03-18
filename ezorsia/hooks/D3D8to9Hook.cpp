#include <windows.h>
#include "../d3d8to9/d3d8types.hpp"
#include "../detours.h"
#include "../d3d8to9/d3d8to9.hpp"

// Function pointer for original Direct3DCreate8
typedef IDirect3D8* (WINAPI* Direct3DCreate8_t)(UINT SDKVersion);
Direct3DCreate8_t pOriginalDirect3DCreate8 = nullptr;

// External declaration from d3d8to9.cpp
extern "C" IDirect3D8* WINAPI CreateDirect3D8Wrapper(UINT SDKVersion);

IDirect3D8* WINAPI Direct3DCreate8_Hook(UINT SDKVersion) {
    OutputDebugStringA("D3D8to9Hook: Direct3DCreate8 called - redirecting to wrapper\n");
    return CreateDirect3D8Wrapper(SDKVersion);
}

class D3D8to9Hook {
public:
    static void Initialize() {
        HMODULE d3d8Module = GetModuleHandle(L"d3d8.dll");
        if (!d3d8Module) d3d8Module = LoadLibrary(L"d3d8.dll");
       
        if (d3d8Module) {
            pOriginalDirect3DCreate8 = (Direct3DCreate8_t)GetProcAddress(d3d8Module, "Direct3DCreate8");
            if (pOriginalDirect3DCreate8) {
                DetourTransactionBegin();
                DetourUpdateThread(GetCurrentThread());
                DetourAttach(&(PVOID&)pOriginalDirect3DCreate8, Direct3DCreate8_Hook);
                if (DetourTransactionCommit() == NO_ERROR) {
                    OutputDebugStringA("D3D8to9Hook: Successfully hooked Direct3DCreate8\n");
                } else {
                    OutputDebugStringA("D3D8to9Hook: FAILED to hook Direct3DCreate8\n");
                    pOriginalDirect3DCreate8 = nullptr;
                }
            }
        }
    }
   
    static void Shutdown() {
        if (pOriginalDirect3DCreate8) {
            DetourTransactionBegin();
            DetourUpdateThread(GetCurrentThread());
            DetourDetach(&(PVOID&)pOriginalDirect3DCreate8, Direct3DCreate8_Hook);
            DetourTransactionCommit();
        }
    }
};

// Exposed init function for dllmain
void InitializeD3D8to9Hook() {
    D3D8to9Hook::Initialize();
}
