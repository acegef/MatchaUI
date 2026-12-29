#include "layout.h"
#include <dwmapi.h>
#pragma comment(lib, "d3d11")
#pragma comment(lib, "dwmapi")

static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (ui::input(h, m, w, l)) return 1;
    if (m == WM_DESTROY) PostQuitMessage(0);
    if (m == WM_SIZE && w == SIZE_RESTORED) ui::show(true);
    return DefWindowProcW(h, m, w, l);
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int) {
    SetProcessDPIAware();
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.lpszClassName = L"MyUI";
    wc.hCursor = LoadCursorW(0, (LPCWSTR)IDC_ARROW);
    RegisterClassW(&wc);
    int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
    HWND wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_APPWINDOW, wc.lpszClassName, L"ImGUIlight", WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU, 0, 0, w, h, 0, 0, inst, 0);
    SetLayeredWindowAttributes(wnd, 0, 255, LWA_ALPHA);
    MARGINS mg{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(wnd, &mg);

    DXGI_SWAP_CHAIN_DESC d{};
    d.BufferCount = 1;
    d.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.OutputWindow = wnd;
    d.SampleDesc.Count = 1;
    d.Windowed = TRUE;
    ComPtr<IDXGISwapChain> chain;
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    if (FAILED(D3D11CreateDeviceAndSwapChain(0, D3D_DRIVER_TYPE_HARDWARE, 0, 0, 0, 0, D3D11_SDK_VERSION, &d, &chain, &dev, 0, &ctx)) || !ui::start(wnd, dev.Get(), ctx.Get(), layout)) {
        MessageBoxW(wnd, L"DirectX 11 could not start.", L"ImGUIlight", MB_ICONERROR);
        return 1;
    }
    ComPtr<ID3D11Texture2D> tex;
    ComPtr<ID3D11RenderTargetView> view;
    chain->GetBuffer(0, IID_PPV_ARGS(&tex));
    if (!tex || FAILED(dev->CreateRenderTargetView(tex.Get(), 0, &view))) return 1;
    ShowWindow(wnd, SW_SHOW);

    for (MSG m{};;) {
        while (PeekMessageW(&m, 0, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                ui::stop();
                return 0;
            }
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        POINT p;
        LONG ex = GetWindowLongW(wnd, GWL_EXSTYLE), to = ui::wantsMouse() ? ex & ~WS_EX_TRANSPARENT : ex | WS_EX_TRANSPARENT;
        if (ex != to) SetWindowLongW(wnd, GWL_EXSTYLE, to);
        if (to & WS_EX_TRANSPARENT && GetCursorPos(&p)) ui::hover(p.x, p.y);
        float bg[4] = {};
        D3D11_VIEWPORT vp{0, 0, (float)w, (float)h, 0, 1};
        ctx->ClearRenderTargetView(view.Get(), bg);
        ctx->OMSetRenderTargets(1, view.GetAddressOf(), 0);
        ctx->RSSetViewports(1, &vp);
        ui::draw();
        int a = ui::windowAction();
        if (a == 1) ShowWindow(wnd, SW_MINIMIZE);
        if (a == 2) DestroyWindow(wnd);
        chain->Present(1, 0);
        if (IsIconic(wnd)) Sleep(50);
    }
}
