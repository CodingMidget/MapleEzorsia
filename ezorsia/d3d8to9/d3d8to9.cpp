#include "d3d8to9.hpp"
#include <stdio.h>

// Forward declaration of the device wrapper implementation
class Direct3DDevice8;
extern IDirect3DDevice8* CreateDirect3DDevice8(IDirect3DDevice9* pDevice9, IDirect3D8* pParent);

// Helper function to convert D3D8 present parameters to D3D9
void ConvertPresentParameters(const D3DPRESENT_PARAMETERS8& p8, D3DPRESENT_PARAMETERS& p9) {
    memset(&p9, 0, sizeof(p9));
    p9.BackBufferWidth = p8.BackBufferWidth;
    p9.BackBufferHeight = p8.BackBufferHeight;
    p9.BackBufferFormat = p8.BackBufferFormat;
    p9.BackBufferCount = p8.BackBufferCount;
    p9.MultiSampleType = p8.MultiSampleType;
    p9.MultiSampleQuality = 0;
    p9.SwapEffect = p8.SwapEffect;
    p9.hDeviceWindow = p8.hDeviceWindow;
    p9.Windowed = p8.Windowed;
    p9.EnableAutoDepthStencil = p8.EnableAutoDepthStencil;
    p9.AutoDepthStencilFormat = p8.AutoDepthStencilFormat;
    p9.Flags = p8.Flags;
    p9.FullScreen_RefreshRateInHz = p8.FullScreen_RefreshRateInHz;
    p9.PresentationInterval = p8.FullScreen_PresentationInterval;
}

// --- IDirect3D8 Wrapper Implementation ---

HRESULT STDMETHODCALLTYPE Direct3D8::QueryInterface(REFIID riid, void** ppvObj)
{
    if (ppvObj == nullptr) return E_POINTER;
    if (riid == IID_IUnknown || riid == IID_IDirect3D8)
    {
        AddRef();
        *ppvObj = this;
        return S_OK;
    }
    return ProxyInterface->QueryInterface(riid, ppvObj);
}

ULONG STDMETHODCALLTYPE Direct3D8::AddRef()
{
    return InterlockedIncrement(&ReferenceCount);
}

ULONG STDMETHODCALLTYPE Direct3D8::Release()
{
    ULONG count = InterlockedDecrement(&ReferenceCount);
    if (count == 0)
    {
        ProxyInterface->Release();
        delete this;
    }
    return count;
}

HRESULT STDMETHODCALLTYPE Direct3D8::RegisterSoftwareDevice(void* pInitializeFunction)
{
    return ProxyInterface->RegisterSoftwareDevice(pInitializeFunction);
}

UINT STDMETHODCALLTYPE Direct3D8::GetAdapterCount()
{
    return ProxyInterface->GetAdapterCount();
}

HRESULT STDMETHODCALLTYPE Direct3D8::GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER8* pIdentifier)
{
    OutputDebugStringA("Direct3D8::GetAdapterIdentifier\n");
    if (pIdentifier == nullptr) return D3DERR_INVALIDCALL;

    D3DADAPTER_IDENTIFIER9 Identifier9;
    HRESULT hr = ProxyInterface->GetAdapterIdentifier(Adapter, Flags, &Identifier9);

    if (SUCCEEDED(hr))
    {
        memset(pIdentifier, 0, sizeof(D3DADAPTER_IDENTIFIER8));
        memcpy(pIdentifier->Driver, Identifier9.Driver, 512);
        memcpy(pIdentifier->Description, Identifier9.Description, 512);
        pIdentifier->DeviceIdentifier = Identifier9.DeviceIdentifier;
        pIdentifier->DriverVersionLowPart = Identifier9.DriverVersion.LowPart;
        pIdentifier->DriverVersionHighPart = Identifier9.DriverVersion.HighPart;
        pIdentifier->VendorId = Identifier9.VendorId;
        pIdentifier->DeviceId = Identifier9.DeviceId;
        pIdentifier->SubSysId = Identifier9.SubSysId;
        pIdentifier->Revision = Identifier9.Revision;
    }

    return hr;
}

UINT STDMETHODCALLTYPE Direct3D8::GetAdapterModeCount(UINT Adapter)
{
    return ProxyInterface->GetAdapterModeCount(Adapter, D3DFMT_X8R8G8B8);
}

HRESULT STDMETHODCALLTYPE Direct3D8::EnumAdapterModes(UINT Adapter, UINT Mode, D3DDISPLAYMODE* pMode)
{
    return ProxyInterface->EnumAdapterModes(Adapter, D3DFMT_X8R8G8B8, Mode, pMode);
}

HRESULT STDMETHODCALLTYPE Direct3D8::GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode)
{
    return ProxyInterface->GetAdapterDisplayMode(Adapter, pMode);
}

HRESULT STDMETHODCALLTYPE Direct3D8::CheckDeviceType(UINT Adapter, D3DDEVTYPE CheckType, D3DFORMAT DisplayFormat, D3DFORMAT BackBufferFormat, BOOL Windowed)
{
    return ProxyInterface->CheckDeviceType(Adapter, CheckType, DisplayFormat, BackBufferFormat, Windowed);
}

HRESULT STDMETHODCALLTYPE Direct3D8::CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat)
{
    return ProxyInterface->CheckDeviceFormat(Adapter, DeviceType, AdapterFormat, Usage, RType, CheckFormat);
}

HRESULT STDMETHODCALLTYPE Direct3D8::CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat, BOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType)
{
    return ProxyInterface->CheckDeviceMultiSampleType(Adapter, DeviceType, SurfaceFormat, Windowed, MultiSampleType, nullptr);
}

HRESULT STDMETHODCALLTYPE Direct3D8::CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat)
{
    return ProxyInterface->CheckDepthStencilMatch(Adapter, DeviceType, AdapterFormat, RenderTargetFormat, DepthStencilFormat);
}

HRESULT STDMETHODCALLTYPE Direct3D8::GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS8* pCaps)
{
    OutputDebugStringA("Direct3D8::GetDeviceCaps\n");
    if (pCaps == nullptr) return D3DERR_INVALIDCALL;
    D3DCAPS9 Caps9;
    HRESULT hr = ProxyInterface->GetDeviceCaps(Adapter, DeviceType, &Caps9);
    if (SUCCEEDED(hr)) memcpy(pCaps, &Caps9, sizeof(D3DCAPS8));
    return hr;
}

HMONITOR STDMETHODCALLTYPE Direct3D8::GetAdapterMonitor(UINT Adapter)
{
    return ProxyInterface->GetAdapterMonitor(Adapter);
}

HRESULT STDMETHODCALLTYPE Direct3D8::CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS8* pPresentationParameters, IDirect3DDevice8** ppReturnedDeviceInterface)
{
    OutputDebugStringA("Direct3D8::CreateDevice - Starting...\n");
    if (pPresentationParameters == nullptr || ppReturnedDeviceInterface == nullptr) return D3DERR_INVALIDCALL;

    D3DPRESENT_PARAMETERS PresentParams;
    ConvertPresentParameters(*pPresentationParameters, PresentParams);

    IDirect3DDevice9* DeviceInterface = nullptr;
    HRESULT hr = ProxyInterface->CreateDevice(Adapter, DeviceType, hFocusWindow, BehaviorFlags, &PresentParams, &DeviceInterface);

    if (SUCCEEDED(hr))
    {
        OutputDebugStringA("Direct3D8::CreateDevice - Success, creating proxy...\n");
        
        // RE-ENABLED ImGui Hooking
        extern void HookD3D9Device(IDirect3DDevice9* pDevice);
        HookD3D9Device(DeviceInterface);

        *ppReturnedDeviceInterface = CreateDirect3DDevice8(DeviceInterface, this);
        OutputDebugStringA("Direct3D8::CreateDevice - Proxy returned to game\n");
        
        pPresentationParameters->BackBufferWidth = PresentParams.BackBufferWidth;
        pPresentationParameters->BackBufferHeight = PresentParams.BackBufferHeight;
        pPresentationParameters->BackBufferFormat = PresentParams.BackBufferFormat;
        pPresentationParameters->FullScreen_RefreshRateInHz = PresentParams.FullScreen_RefreshRateInHz;
    }

    return hr;
}

extern "C" IDirect3D8* WINAPI CreateDirect3D8Wrapper(UINT SDKVersion)
{
    LoadLibrary(TEXT("d3dx9_43.dll"));
    IDirect3D9* d3d9 = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d9) return nullptr;
    return new Direct3D8(d3d9);
}
