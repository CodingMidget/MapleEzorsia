#include <windows.h>
#include <d3d9.h>
#include <stdio.h>
#include "../detours.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_win32.h"
#include "../imgui/imgui_impl_dx9.h"
#include "../Memory.h"

// Function pointers for original D3D9 methods
typedef HRESULT(WINAPI* EndScene_t)(LPDIRECT3DDEVICE9);
typedef HRESULT(WINAPI* Reset_t)(LPDIRECT3DDEVICE9, D3DPRESENT_PARAMETERS*);

EndScene_t oEndScene = nullptr;
Reset_t oReset = nullptr;

// Global variables
static LPDIRECT3DDEVICE9 g_pd3dDevice = nullptr;
static bool g_ImGuiInitialized = false;
static HWND g_GameWindow = nullptr;
WNDPROC oWndProc = nullptr;

// Forward declarations
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI WndProc_Hook(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

HWND FindGameWindow() {
    HWND hwnd = FindWindow(NULL, L"MapleStory");
    if (!hwnd) hwnd = FindWindow(NULL, L"MapleStory Client");
    if (!hwnd) hwnd = FindWindow(L"MapleStoryClass", NULL);
    if (!hwnd) {
        DWORD pid = GetCurrentProcessId();
        struct EnumData { DWORD pid; HWND hwnd; } data = { pid, NULL };
        EnumWindows([](HWND h, LPARAM lp) -> BOOL {
            EnumData* d = (EnumData*)lp;
            DWORD p; GetWindowThreadProcessId(h, &p);
            if (p == d->pid && GetWindow(h, GW_OWNER) == NULL && IsWindowVisible(h)) {
                d->hwnd = h; return FALSE;
            }
            return TRUE;
        }, (LPARAM)&data);
        hwnd = data.hwnd;
    }
    return hwnd;
}

// Hook EndScene to render ImGui
HRESULT WINAPI EndScene_Hook(LPDIRECT3DDEVICE9 pDevice) {
    if (!g_ImGuiInitialized && pDevice) {
        g_pd3dDevice = pDevice;
        g_GameWindow = FindGameWindow();
       
        if (g_GameWindow) {
            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
            io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
           
            ImGui::StyleColorsDark();
           
            ImGui_ImplWin32_Init(g_GameWindow);
            ImGui_ImplDX9_Init(pDevice);
           
            oWndProc = (WNDPROC)SetWindowLongPtr(g_GameWindow, GWLP_WNDPROC, (LONG_PTR)WndProc_Hook);
           
            g_ImGuiInitialized = true;
            OutputDebugStringA("ImGui: Initialized via EndScene hook\n");
        }
    }
   
    if (g_ImGuiInitialized && pDevice == g_pd3dDevice) {
        static bool show_overlay = true;
        static bool limit_speed = false;

        // Toggle overlay with Insert key
        static bool insert_pressed = false;
        if (GetAsyncKeyState(VK_INSERT) & 0x8000) {
            if (!insert_pressed) {
                show_overlay = !show_overlay;
                insert_pressed = true;
            }
        } else {
            insert_pressed = false;
        }

        if (show_overlay) {
            ImGui_ImplDX9_NewFrame();
            ImGui_ImplWin32_NewFrame();
            ImGui::NewFrame();
            
            ImGui::Begin("Ezorsia Direct3D9 Overlay", &show_overlay);
            ImGui::Text("Direct3D 8 to 9 Wrapper Active");
            ImGui::Separator();
            
            if (ImGui::Checkbox("Limit Speed Cap (140)", &limit_speed)) {
                if (limit_speed) {
                    Memory::WriteValue(0x00780746, 140);
                    Memory::WriteValue(0x008c4287, 140);
                    Memory::WriteValue(0x0094D91F, 140);
                } else {
                    Memory::WriteValue(0x00780746, 900);
                    Memory::WriteValue(0x008c4287, 900);
                    Memory::WriteValue(0x0094D91F, 900);
                }
            }

            ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
            ImGui::End();

            ImGui::EndFrame();
            ImGui::Render();
            ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
        }
    }
   
    return oEndScene(pDevice);
}

// Handle device reset
HRESULT WINAPI Reset_Hook(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters) {
    if (g_ImGuiInitialized) {
        ImGui_ImplDX9_InvalidateDeviceObjects();
    }
   
    HRESULT result = oReset(pDevice, pPresentationParameters);
   
    if (g_ImGuiInitialized && SUCCEEDED(result)) {
        ImGui_ImplDX9_CreateDeviceObjects();
    }
   
    return result;
}

LRESULT WINAPI WndProc_Hook(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_ImGuiInitialized) {
        if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
            return true;
       
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse || io.WantCaptureKeyboard)
            return true;
    }
    return CallWindowProc(oWndProc, hWnd, msg, wParam, lParam);
}

// Manual hook installer (called when device is created)
void HookD3D9Device(IDirect3DDevice9* pDevice) {
    if (oEndScene != nullptr) return; // Already hooked

    void** vtable = *(void***)pDevice;
    oEndScene = (EndScene_t)vtable[42];
    oReset = (Reset_t)vtable[16];

    OutputDebugStringA("ImGui: Attaching hooks to game device...\n");

    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());
    DetourAttach(&(PVOID&)oEndScene, EndScene_Hook);
    DetourAttach(&(PVOID&)oReset, Reset_Hook);
    if (DetourTransactionCommit() == NO_ERROR) {
        OutputDebugStringA("ImGui: Hooks attached successfully\n");
    } else {
        OutputDebugStringA("ImGui: FAILED to attach hooks\n");
    }
}
