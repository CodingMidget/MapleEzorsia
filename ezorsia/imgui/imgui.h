#pragma once
#include <windows.h>
#include <d3d9.h>

// Improved ImGui header stub to allow compilation of hooks and UI features
// The user should replace this with the full ImGui library

#define IMGUI_CHECKVERSION() (void)0
#define IMGUI_IMPL_API 

namespace ImGui {
    struct ImGuiIO {
        float Framerate;
        bool WantCaptureMouse;
        bool WantCaptureKeyboard;
        int ConfigFlags;
    };
    
    inline ImGuiIO& GetIO() { static ImGuiIO io = {60.0f, false, false, 0}; return io; }
    inline void CreateContext() {}
    inline void StyleColorsDark() {}
    inline void NewFrame() {}
    inline void EndFrame() {}
    inline void Render() {}
    inline void* GetDrawData() { return nullptr; }
    
    inline bool Begin(const char*, bool* = nullptr) { return true; }
    inline void End() {}
    inline void Text(const char*, ...) {}
    inline bool Button(const char*) { return false; }
    inline bool Checkbox(const char* label, bool* v) { return false; } 
    inline void Separator() {}
    inline void CollapsingHeader(const char*) {}
    inline void ShowDemoWindow(bool*) {}
}

// Bring ImGuiIO into the global namespace if needed by hooks
// but standard is using it via ImGui::ImGuiIO
typedef ImGui::ImGuiIO ImGuiIO;

typedef int ImGuiConfigFlags;
#define ImGuiConfigFlags_NavEnableKeyboard 1
#define ImGuiConfigFlags_NoMouseCursorChange 2

// Backend stubs
inline bool ImGui_ImplWin32_Init(HWND) { return true; }
inline void ImGui_ImplWin32_NewFrame() {}
inline bool ImGui_ImplDX9_Init(IDirect3DDevice9*) { return true; }
inline void ImGui_ImplDX9_NewFrame() {}
inline void ImGui_ImplDX9_RenderDrawData(void*) {}
inline void ImGui_ImplDX9_InvalidateDeviceObjects() {}
inline void ImGui_ImplDX9_CreateDeviceObjects() {}
inline void ImGui_ImplDX9_Shutdown() {}
inline void ImGui_ImplWin32_Shutdown() {}
inline void DestroyContext() {}

// Stub implementation of the WndProc handler to satisfy the linker
inline LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) { return 0; }
