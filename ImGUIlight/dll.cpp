#include "layout.h"
#pragma comment(lib, "d3d11")
#define API extern "C" __declspec(dllexport)

typedef void (*Call)(const char* name, const char* value);

API bool ui_init(HWND h, ID3D11Device* d, ID3D11DeviceContext* c) { return ui::start(h, d, c, layout); }
API void ui_draw() { ui::draw(), ui::windowAction(); }
API bool ui_wnd(HWND h, UINT m, WPARAM w, LPARAM l) { return ui::input(h, m, w, l); }
API void ui_stop() { ui::stop(); }
API void ui_show(bool v) { ui::show(v); }
API void ui_notify(const char* a, const char* b) { ui::notify(a, b); }
API void ui_words(const char* v) { ui::words(v); }
API void ui_log(const char* n, const char* v, int lv) { ui::log(n, v, lv); }
API void ui_clear(const char* n) { ui::clear(n); }
API void ui_settext(const char* n, const char* v) { ui::setText(n, v); }

API const char* ui_text(const char* n) {
    static std::string s;
    return (s = ui::text(n)).c_str();
}

API float ui_get(const char* n, int i) { return ui::get(n, i); }

API void ui_set(const char* n, int i, float v) { ui::set(n, i, v); }

API void ui_on(const char* n, Call c) {
    if (!strcmp(n, "*")) ui::onAny([c](auto& n, auto& v) { c(n.c_str(), v.c_str()); });
    else ui::on(n, [c, k = std::string(n)](auto& v) { c(k.c_str(), v.c_str()); });
}

typedef HRESULT(STDMETHODCALLTYPE* Prs)(IDXGISwapChain*, UINT, UINT);
typedef HRESULT(STDMETHODCALLTYPE* Rsz)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
static Prs op0;
static Rsz op1;
static WNDPROC owp;
static HWND hwn;
static void** vt;
static volatile LONG bsy, off;

static LRESULT CALLBACK hwp(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (!off && ui::input(h, m, w, l)) return 1;
    return CallWindowProcW(owp, h, m, w, l);
}

static HRESULT STDMETHODCALLTYPE hpr(IDXGISwapChain* s, UINT a, UINT b) {
    InterlockedIncrement(&bsy);
    static ComPtr<ID3D11Device> d;
    static ComPtr<ID3D11DeviceContext> c;
    DXGI_SWAP_CHAIN_DESC e;
    if (off) {
        if (off == 1) {
            ui::stop();
            c.Reset();
            d.Reset();
            off = 2;
        }
    } else if (!(b & DXGI_PRESENT_TEST) && SUCCEEDED(s->GetDesc(&e))) {
        if (!hwn && SUCCEEDED(s->GetDevice(IID_PPV_ARGS(&d)))) {
            d->GetImmediateContext(&c);
            if (ui::start(e.OutputWindow, d.Get(), c.Get(), layout)) {
                hwn = e.OutputWindow;
                owp = (WNDPROC)SetWindowLongPtrW(hwn, GWLP_WNDPROC, (LONG_PTR)hwp);
            }
        }
        ComPtr<ID3D11Texture2D> t;
        ComPtr<ID3D11RenderTargetView> v;
        if (hwn == e.OutputWindow && SUCCEEDED(s->GetBuffer(0, IID_PPV_ARGS(&t))) && SUCCEEDED(d->CreateRenderTargetView(t.Get(), 0, &v))) {
            ID3D11RenderTargetView* o[8]{};
            ComPtr<ID3D11DepthStencilView> z;
            D3D11_VIEWPORT p[16], q{0, 0, (float)e.BufferDesc.Width, (float)e.BufferDesc.Height, 0, 1};
            UINT n = 16;
            c->OMGetRenderTargets(8, o, &z);
            c->RSGetViewports(&n, p);
            c->OMSetRenderTargets(1, v.GetAddressOf(), 0);
            c->RSSetViewports(1, &q);
            ui::draw(), ui::windowAction();
            c->OMSetRenderTargets(8, o, z.Get());
            c->RSSetViewports(n, p);
            for (auto i : o)
                if (i) i->Release();
        }
    }
    auto r = op0(s, a, b);
    InterlockedDecrement(&bsy);
    return r;
}

static HRESULT STDMETHODCALLTYPE hrs(IDXGISwapChain* s, UINT n, UINT w, UINT h, DXGI_FORMAT f, UINT g) {
    InterlockedIncrement(&bsy);
    auto r = op1(s, n, w, h, f, g);
    InterlockedDecrement(&bsy);
    return r;
}

static void vsw(int i, void* p) {
    DWORD o;
    VirtualProtect(vt + i, 8, PAGE_READWRITE, &o);
    InterlockedExchangePointer(vt + i, p);
    VirtualProtect(vt + i, 8, o, &o);
}

API DWORD WINAPI ui_hook(void*) {
    if (vt || !GetModuleHandleW(L"d3d11.dll")) return 1;
    HWND h = CreateWindowW(L"STATIC", L"", 0, 0, 0, 8, 8, 0, 0, 0, 0);
    DXGI_SWAP_CHAIN_DESC d{};
    d.BufferCount = 1;
    d.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.OutputWindow = h;
    d.SampleDesc.Count = 1;
    d.Windowed = TRUE;
    ComPtr<IDXGISwapChain> s;
    ComPtr<ID3D11Device> dv;
    HRESULT r = D3D11CreateDeviceAndSwapChain(0, D3D_DRIVER_TYPE_HARDWARE, 0, 0, 0, 0, D3D11_SDK_VERSION, &d, &s, &dv, 0, 0);
    if (SUCCEEDED(r)) {
        vt = *(void***)s.Get();
        op0 = (Prs)vt[8];
        op1 = (Rsz)vt[13];
        vsw(8, (void*)hpr);
        vsw(13, (void*)hrs);
    }
    s.Reset();
    DestroyWindow(h);
    return SUCCEEDED(r) ? 0 : 2;
}

API DWORD WINAPI ui_unhook(void*) {
    if (!vt) return 1;
    InterlockedCompareExchange(&off, hwn ? 1 : 2, 0);
    for (int i = 0; off != 2 && i < 200; i++) Sleep(10);
    if (off != 2) {
        off = 0;
        return 2;
    }
    if (owp && (WNDPROC)GetWindowLongPtrW(hwn, GWLP_WNDPROC) == hwp) SetWindowLongPtrW(hwn, GWLP_WNDPROC, (LONG_PTR)owp);
    vsw(8, (void*)op0);
    vsw(13, (void*)op1);
    Sleep(50);
    while (bsy) Sleep(5);
    Sleep(100);
    HMODULE m = 0;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)ui_unhook, &m);
    FreeLibraryAndExitThread(m, 0);
}
