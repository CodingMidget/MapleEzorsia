#include "d3d8to9.hpp"

// Forward declaration
class Direct3D8;

class Direct3DDevice8 : public IDirect3DDevice8
{
private:
    IDirect3DDevice9* ProxyInterface;
    ULONG ReferenceCount;
    IDirect3D8* Parent;

public:
    Direct3DDevice8(IDirect3DDevice9* pDevice9, IDirect3D8* pParent)
        : ProxyInterface(pDevice9), ReferenceCount(1), Parent(pParent) {
        if (Parent) Parent->AddRef();
        OutputDebugStringA("Direct3DDevice8: Created wrapper instance\n");
    }

    ~Direct3DDevice8() {
        if (Parent) Parent->Release();
        OutputDebugStringA("Direct3DDevice8: Destroyed wrapper instance\n");
    }

    // IUnknown
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override {
        if (riid == IID_IUnknown || riid == IID_IDirect3DDevice8) {
            AddRef();
            *ppvObj = this;
            return S_OK;
        }
        return ProxyInterface->QueryInterface(riid, ppvObj);
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() override { 
        return InterlockedIncrement(&ReferenceCount); 
    }
    virtual ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = InterlockedDecrement(&ReferenceCount);
        if (count == 0) { 
            ProxyInterface->Release(); 
            delete this; 
        }
        return count;
    }

    // IDirect3DDevice8 methods
    virtual HRESULT STDMETHODCALLTYPE TestCooperativeLevel() override { return ProxyInterface->TestCooperativeLevel(); }
    virtual UINT STDMETHODCALLTYPE GetAvailableTextureMem() override { return ProxyInterface->GetAvailableTextureMem(); }
    virtual HRESULT STDMETHODCALLTYPE ResourceManagerDiscardBytes(DWORD Bytes) override { return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetDirect3D(IDirect3D8** ppD3D8) override { 
        OutputDebugStringA("Dev8: GetDirect3D\n");
        if (ppD3D8) { *ppD3D8 = Parent; if (Parent) Parent->AddRef(); return S_OK; }
        return D3DERR_INVALIDCALL;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3DCAPS8* pCaps) override { OutputDebugStringA("Dev8: GetDeviceCaps\n"); return ProxyInterface->GetDeviceCaps(pCaps); }
    virtual HRESULT STDMETHODCALLTYPE GetDisplayMode(D3DDISPLAYMODE* pMode) override { return ProxyInterface->GetDisplayMode(0, pMode); }
    virtual HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) override { return ProxyInterface->GetCreationParameters(pParameters); }
    virtual HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT XHotSpot, UINT YHotSpot, IDirect3DSurface8* pCursorBitmap) override { return E_NOTIMPL; }
    virtual void STDMETHODCALLTYPE SetCursorPosition(UINT XScreenSpace, UINT YScreenSpace, DWORD Flags) override { ProxyInterface->SetCursorPosition(XScreenSpace, YScreenSpace, Flags); }
    virtual BOOL STDMETHODCALLTYPE ShowCursor(BOOL bShow) override { return ProxyInterface->ShowCursor(bShow); }
    virtual HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS8* pPresentationParameters, IDirect3DSwapChain8** pSwapChain) override { return E_NOTIMPL; }
    
    virtual HRESULT STDMETHODCALLTYPE Reset(D3DPRESENT_PARAMETERS8* pPresentationParameters) override {
        OutputDebugStringA("Dev8: Reset\n");
        D3DPRESENT_PARAMETERS pp9;
        ConvertPresentParameters(*pPresentationParameters, pp9);
        HRESULT hr = ProxyInterface->Reset(&pp9);
        if (SUCCEEDED(hr)) {
             pPresentationParameters->BackBufferWidth = pp9.BackBufferWidth;
             pPresentationParameters->BackBufferHeight = pp9.BackBufferHeight;
             pPresentationParameters->BackBufferFormat = pp9.BackBufferFormat;
        }
        return hr;
    }
    
    virtual HRESULT STDMETHODCALLTYPE Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) override {
        return ProxyInterface->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
    }
    
    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT BackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface8** ppBackBuffer) override { 
        OutputDebugStringA("Dev8: GetBackBuffer (STUB)\n");
        return E_NOTIMPL; 
    }
    
    virtual HRESULT STDMETHODCALLTYPE GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) override { return ProxyInterface->GetRasterStatus(0, pRasterStatus); }
    virtual void STDMETHODCALLTYPE SetGammaRamp(DWORD Flags, const D3DGAMMARAMP* pRamp) override { ProxyInterface->SetGammaRamp(0, Flags, pRamp); }
    virtual void STDMETHODCALLTYPE GetGammaRamp(D3DGAMMARAMP* pRamp) override { ProxyInterface->GetGammaRamp(0, pRamp); }

    // Resource Creation
    virtual HRESULT STDMETHODCALLTYPE CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture8** ppTexture) override { 
        OutputDebugStringA("Dev8: CreateTexture\n");
        return E_NOTIMPL; 
    }
    virtual HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture8** ppVolumeTexture) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture8** ppCubeTexture) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer8** ppVertexBuffer) override { 
        OutputDebugStringA("Dev8: CreateVertexBuffer\n");
        return E_NOTIMPL; 
    }
    virtual HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer8** ppIndexBuffer) override { 
        OutputDebugStringA("Dev8: CreateIndexBuffer\n");
        return E_NOTIMPL; 
    }
    
    virtual HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, BOOL Lockable, IDirect3DSurface8** ppSurface) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, IDirect3DSurface8** ppSurface) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CreateImageSurface(UINT Width, UINT Height, D3DFORMAT Format, IDirect3DSurface8** ppSurface) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CopyRects(IDirect3DSurface8* pSourceSurface, const RECT* pSourceRectsArray, UINT cRects, IDirect3DSurface8* pDestinationSurface, const POINT* pDestPointsArray) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE UpdateTexture(IDirect3DBaseTexture8* pSourceTexture, IDirect3DBaseTexture8* pDestinationTexture) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE GetFrontBuffer(IDirect3DSurface8* pDestSurface) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE SetRenderTarget(IDirect3DSurface8* pRenderTarget, IDirect3DSurface8* pNewZStencil) override { 
        OutputDebugStringA("Dev8: SetRenderTarget\n");
        return ProxyInterface->SetRenderTarget(0, (IDirect3DSurface9*)pRenderTarget); 
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderTarget(IDirect3DSurface8** ppRenderTarget) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(IDirect3DSurface8** ppZStencilSurface) override { return E_NOTIMPL; }

    virtual HRESULT STDMETHODCALLTYPE BeginScene() override { 
        static bool logged = false;
        if (!logged) { OutputDebugStringA("Dev8: BeginScene (First Call)\n"); logged = true; }
        return ProxyInterface->BeginScene(); 
    }
    virtual HRESULT STDMETHODCALLTYPE EndScene() override { return ProxyInterface->EndScene(); }
    virtual HRESULT STDMETHODCALLTYPE Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil) override { return ProxyInterface->Clear(Count, pRects, Flags, Color, Z, Stencil); }
    virtual HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) override { return ProxyInterface->SetTransform(State, pMatrix); }
    virtual HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) override { return ProxyInterface->GetTransform(State, pMatrix); }
    virtual HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) override { return ProxyInterface->MultiplyTransform(State, pMatrix); }
    virtual HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT8* pViewport) override { 
        OutputDebugStringA("Dev8: SetViewport\n");
        D3DVIEWPORT9 vp9 = { pViewport->X, pViewport->Y, pViewport->Width, pViewport->Height, pViewport->MinZ, pViewport->MaxZ };
        return ProxyInterface->SetViewport(&vp9);
    }
    virtual HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT8* pViewport) override { 
        D3DVIEWPORT9 vp9;
        HRESULT hr = ProxyInterface->GetViewport(&vp9);
        if (SUCCEEDED(hr)) {
            pViewport->X = vp9.X; pViewport->Y = vp9.Y; pViewport->Width = vp9.Width; pViewport->Height = vp9.Height;
            pViewport->MinZ = vp9.MinZ; pViewport->MaxZ = vp9.MaxZ;
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL8* pMaterial) override { return ProxyInterface->SetMaterial((const D3DMATERIAL9*)pMaterial); }
    virtual HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL8* pMaterial) override { return ProxyInterface->GetMaterial((D3DMATERIAL9*)pMaterial); }
    virtual HRESULT STDMETHODCALLTYPE SetLight(DWORD Index, const D3DLIGHT8* pLight) override { return ProxyInterface->SetLight(Index, (const D3DLIGHT9*)pLight); }
    virtual HRESULT STDMETHODCALLTYPE GetLight(DWORD Index, D3DLIGHT8* pLight) override { return ProxyInterface->GetLight(Index, (D3DLIGHT9*)pLight); }
    virtual HRESULT STDMETHODCALLTYPE LightEnable(DWORD Index, BOOL Enable) override { return ProxyInterface->LightEnable(Index, Enable); }
    virtual HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD Index, BOOL* pEnable) override { return ProxyInterface->GetLightEnable(Index, pEnable); }
    virtual HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD Index, const float* pPlane) override { return ProxyInterface->SetClipPlane(Index, pPlane); }
    virtual HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD Index, float* pPlane) override { return ProxyInterface->GetClipPlane(Index, pPlane); }
    virtual HRESULT STDMETHODCALLTYPE SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) override { 
        static bool last_logged = false;
        if (!last_logged) { OutputDebugStringA("Dev8: SetRenderState (First Call)\n"); last_logged = true; }
        return ProxyInterface->SetRenderState(State, Value); 
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) override { return ProxyInterface->GetRenderState(State, pValue); }
    virtual HRESULT STDMETHODCALLTYPE BeginStateBlock() override { return ProxyInterface->BeginStateBlock(); }
    virtual HRESULT STDMETHODCALLTYPE EndStateBlock(DWORD* pToken) override { return ProxyInterface->EndStateBlock((IDirect3DStateBlock9**)pToken); }
    virtual HRESULT STDMETHODCALLTYPE ApplyStateBlock(DWORD Token) override { return ((IDirect3DStateBlock9*)Token)->Apply(); }
    virtual HRESULT STDMETHODCALLTYPE CaptureStateBlock(DWORD Token) override { return ((IDirect3DStateBlock9*)Token)->Capture(); }
    virtual HRESULT STDMETHODCALLTYPE DeleteStateBlock(DWORD Token) override { ((IDirect3DStateBlock9*)Token)->Release(); return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE Type, DWORD* pToken) override { return ProxyInterface->CreateStateBlock(Type, (IDirect3DStateBlock9**)pToken); }
    virtual HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS8* pClipStatus) override { return ProxyInterface->SetClipStatus((const D3DCLIPSTATUS9*)pClipStatus); }
    virtual HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS8* pClipStatus) override { return ProxyInterface->GetClipStatus((D3DCLIPSTATUS9*)pClipStatus); }
    virtual HRESULT STDMETHODCALLTYPE GetTexture(DWORD Stage, IDirect3DBaseTexture8** ppTexture) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE SetTexture(DWORD Stage, IDirect3DBaseTexture8* pTexture) override { 
        return ProxyInterface->SetTexture(Stage, (IDirect3DBaseTexture9*)pTexture); 
    }
    virtual HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue) override { return ProxyInterface->GetTextureStageState(Stage, Type, pValue); }
    virtual HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value) override { return ProxyInterface->SetTextureStageState(Stage, Type, Value); }
    virtual HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD* pNumPasses) override { return ProxyInterface->ValidateDevice(pNumPasses); }
    virtual HRESULT STDMETHODCALLTYPE GetInfo(DWORD DevInfoID, void* pDevInfoStruct, DWORD DevInfoStructSize) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT PaletteNumber, const PALETTEENTRY* pEntries) override { return ProxyInterface->SetPaletteEntries(PaletteNumber, pEntries); }
    virtual HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT PaletteNumber, PALETTEENTRY* pEntries) override { return ProxyInterface->GetPaletteEntries(PaletteNumber, pEntries); }
    virtual HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT PaletteNumber) override { return ProxyInterface->SetCurrentTexturePalette(PaletteNumber); }
    virtual HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT* pPaletteNumber) override { return ProxyInterface->GetCurrentTexturePalette(pPaletteNumber); }
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) override { return ProxyInterface->DrawPrimitive(PrimitiveType, StartVertex, PrimitiveCount); }
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT MinIndex, UINT NumVertices, UINT startIndex, UINT primCount) override { return ProxyInterface->DrawIndexedPrimitive(PrimitiveType, 0, MinIndex, NumVertices, startIndex, primCount); }
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) override { return ProxyInterface->DrawPrimitiveUP(PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride); }
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertexIndices, UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) override { return ProxyInterface->DrawIndexedPrimitiveUP(PrimitiveType, MinVertexIndex, NumVertexIndices, PrimitiveCount, pIndexData, IndexDataFormat, pVertexStreamZeroData, VertexStreamZeroStride); }
    virtual HRESULT STDMETHODCALLTYPE ProcessVertices(UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer8* pDestBuffer, DWORD Flags) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD* pDeclaration, const DWORD* pFunction, DWORD* pHandle, DWORD Usage) override { 
        OutputDebugStringA("Dev8: CreateVertexShader\n");
        return E_NOTIMPL; 
    }
    virtual HRESULT STDMETHODCALLTYPE SetVertexShader(DWORD Handle) override { return ProxyInterface->SetVertexShader((IDirect3DVertexShader9*)Handle); }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShader(DWORD* pHandle) override { return ProxyInterface->GetVertexShader((IDirect3DVertexShader9**)pHandle); }
    virtual HRESULT STDMETHODCALLTYPE DeleteVertexShader(DWORD Handle) override { if (Handle) ((IDirect3DVertexShader9*)Handle)->Release(); return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) override { return ProxyInterface->SetVertexShaderConstantF(Register, (const float*)pConstantData, ConstantCount); }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) override { return ProxyInterface->GetVertexShaderConstantF(Register, (float*)pConstantData, ConstantCount); }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderDeclaration(DWORD Handle, void* pData, DWORD* pSize) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderFunction(DWORD Handle, void* pData, DWORD* pSize) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer8* pStreamData, UINT Stride) override { return ProxyInterface->SetStreamSource(StreamNumber, (IDirect3DVertexBuffer9*)pStreamData, 0, Stride); }
    virtual HRESULT STDMETHODCALLTYPE GetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer8** ppStreamData, UINT* pStride) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE SetIndices(IDirect3DIndexBuffer8* pIndexData, UINT BaseVertexIndex) override { return ProxyInterface->SetIndices((IDirect3DIndexBuffer9*)pIndexData); }
    virtual HRESULT STDMETHODCALLTYPE GetIndices(IDirect3DIndexBuffer8** ppIndexData, UINT* pBaseVertexIndex) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD* pFunction, DWORD* pHandle) override { 
        OutputDebugStringA("Dev8: CreatePixelShader\n");
        return E_NOTIMPL; 
    }
    virtual HRESULT STDMETHODCALLTYPE SetPixelShader(DWORD Handle) override { return ProxyInterface->SetPixelShader((IDirect3DPixelShader9*)Handle); }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShader(DWORD* pHandle) override { return ProxyInterface->GetPixelShader((IDirect3DPixelShader9**)pHandle); }
    virtual HRESULT STDMETHODCALLTYPE DeletePixelShader(DWORD Handle) override { if (Handle) ((IDirect3DPixelShader9*)Handle)->Release(); return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) override { return ProxyInterface->SetPixelShaderConstantF(Register, (const float*)pConstantData, ConstantCount); }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) override { return ProxyInterface->GetPixelShaderConstantF(Register, (float*)pConstantData, ConstantCount); }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderFunction(DWORD Handle, void* pData, DWORD* pSize) override { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT Handle, const float* pNumSegs, const D3DRECTPATCH_INFO* pPatchInfo) override { return ProxyInterface->DrawRectPatch(Handle, pNumSegs, pPatchInfo); }
    virtual HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT Handle, const float* pNumSegs, const D3DTRIPATCH_INFO* pPatchInfo) override { return ProxyInterface->DrawTriPatch(Handle, pNumSegs, pPatchInfo); }
    virtual HRESULT STDMETHODCALLTYPE DeletePatch(UINT Handle) override { return ProxyInterface->DeletePatch(Handle); }
};

IDirect3DDevice8* CreateDirect3DDevice8(IDirect3DDevice9* pDevice9, IDirect3D8* pParent)
{
    return new Direct3DDevice8(pDevice9, pParent);
}
