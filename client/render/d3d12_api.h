// =============================================================================
//  d3d12_api.h - The two DirectX 12 functions Luma calls, found BY NAME
// =============================================================================
//  WHY: since an update on 2026-11-26, Minecraft brings its own d3d12.dll in
//  its folder (a small go-between that passes the calls to the real one). In
//  it, D3D12CreateDevice is function number 1; in Windows' d3d12.dll it's
//  number 101. Luma used to ask for it BY NUMBER (that's how d3d12.lib links
//  it), so with the game's copy Windows couldn't find number 101, showed the
//  "ordinal 101 not found" message and Luma never loaded.
//
//  NOW: Luma doesn't link d3d12.lib at all. The first time, it asks the
//  d3d12.dll already in the game (the game's copy or Windows') for each
//  function by its NAME, which is the same in both.
// =============================================================================
#pragma once

#include <windows.h>
#include <d3d12.h>

namespace luma::render::d3d12api {

inline HMODULE Module() {
    HMODULE m = GetModuleHandleW(L"d3d12.dll");
    if (m == nullptr) m = LoadLibraryW(L"d3d12.dll");  // (not loaded yet: the same one the game would use)
    return m;
}

inline HRESULT CreateDevice(IUnknown* adapter, D3D_FEATURE_LEVEL level, REFIID riid, void** device) {
    using Fn = HRESULT(WINAPI*)(IUnknown*, D3D_FEATURE_LEVEL, REFIID, void**);
    static const auto fn = reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(Module(), "D3D12CreateDevice")));
    return fn != nullptr ? fn(adapter, level, riid, device) : E_NOTIMPL;
}

inline HRESULT SerializeRootSignature(const D3D12_ROOT_SIGNATURE_DESC* desc, D3D_ROOT_SIGNATURE_VERSION version, ID3DBlob** blob,
                                      ID3DBlob** errors) {
    using Fn = HRESULT(WINAPI*)(const D3D12_ROOT_SIGNATURE_DESC*, D3D_ROOT_SIGNATURE_VERSION, ID3DBlob**, ID3DBlob**);
    static const auto fn = reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(Module(), "D3D12SerializeRootSignature")));
    return fn != nullptr ? fn(desc, version, blob, errors) : E_NOTIMPL;
}

}  // namespace luma::render::d3d12api
