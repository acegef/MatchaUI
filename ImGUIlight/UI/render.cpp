#include "draw.h"
#include <d3dcompiler.h>
#include <wincodec.h>
#pragma comment(lib, "d3dcompiler")
#pragma comment(lib, "windowscodecs")
#pragma comment(lib, "ole32")

namespace ui {
struct Target {
    ComPtr<ID3D11Texture2D> t;
    ComPtr<ID3D11ShaderResourceView> s;
    ComPtr<ID3D11RenderTargetView> r;
    int k, w, h, m;
    DXGI_FORMAT f;
    unsigned u;
};

struct Shader {
    float sz[4], r[4], c[4], c2[4], sc[4], g[4], im[4], gl[4], rs[4], st[4], li[4], lc[4], ti[4];
};

struct Pass {
    Shader c;
    ID3D11ShaderResourceView* v;
    int w, h, l;
    float bs, ix, iy;
};

static ComPtr<ID3D11VertexShader> vs;

static ComPtr<ID3D11PixelShader> ps, pb;

static ComPtr<ID3D11Buffer> cb;

static ComPtr<ID3D11SamplerState> sm;

static ComPtr<ID3D11RasterizerState> ra;

static std::vector<Target> rts;

static ID3D11ShaderResourceView* sr[2];

static const char* hs = R"(
cbuffer B : register(b10) { float4 sz, r, c, c2, sc, g, im, gl, rs, st, li, lc, ti; };
Texture2D t0 : register(t10);
Texture2D t1 : register(t11);
SamplerState s0 : register(s10);
struct V { float4 p : SV_POSITION; float4 c : COLOR0; float2 u : TEXCOORD0; };

V vs(uint i : SV_VertexID) {
    V o;
    o.u = float2((i << 1) & 2, i & 2);
    o.p = float4(o.u * float2(2, -2) + float2(-1, 1), 0, 1);
    o.c = 1;
    return o;
}

float4 pb(V v) : SV_Target {
    float s = max(sz.z, .01);
    int n = min(24, (int)ceil(s * 3));
    float4 a = 0;
    float t = 0;
    for (int i = -n; i <= n; i++) {
        float k = exp(-.5 * i * i / (s * s));
        a += t0.SampleLevel(s0, v.u + sz.xy * i, sz.w) * k;
        t += k;
    }
    return a / t;
}

float ns(float2 p) {
    float2 i = floor(p), f = frac(p);
    f = f * f * (3 - 2 * f);
    float4 a = frac(sin(float4(dot(i, float2(127.1, 311.7)), dot(i + float2(1, 0), float2(127.1, 311.7)), dot(i + float2(0, 1), float2(127.1, 311.7)), dot(i + 1, float2(127.1, 311.7)))) * 43758.5453);
    return lerp(lerp(a.x, a.y, f.x), lerp(a.z, a.w, f.x), f.y);
}

float fb(float2 p) {
    float r = 0, a = .5;
    for (int i = 0; i < 5; i++) {
        r += ns(p) * a;
        p = p * 2.03 + 17;
        a *= .5;
    }
    return r;
}

float h1(float2 p) {
    float3 q = frac(p.xyx * .1031);
    q += dot(q, q.yzx + 33.33);
    return frac((q.x + q.y) * q.z);
}

float sd(float2 p, float2 h, float r, float n) {
    float2 q = abs(p) - h + r, m = max(q, 0);
    float i = min(max(q.x, q.y), 0);
    if (r < .5) n = 2;
    float l = pow(pow(m.x, n) + pow(m.y, n), 1 / n);
    if (l < 1e-4) return i - r;
    float k = length(pow(m / l, n - 1));
    return (l - r) / lerp(1, max(k, .4), saturate(l / max(r, 1)));
}

float cv(float d, float s) {
    float x = d / (max(s, .01) * 1.4142);
    float e = .5 - .5 * sign(x) * sqrt(1 - exp(-1.2732 * x * x));
    return lerp(saturate(.5 - d), e, saturate(s * 2));
}

float gs(float x) { return .5 + .5 * sign(x) * sqrt(1 - exp(-1.2732 * x * x)); }

float swatch(float2 p, float2 h, float s) {
    s = max(s, .5);
    float a = clamp(-3 * s, p.y - h.y, p.y + h.y), b = clamp(3 * s, p.y - h.y, p.y + h.y), t = (b - a) / 12, o = 0, k = s * 1.4142;
    for (int i = 0; i < 12; i++) {
        float y = a + t * (i + .5), z = p.y - y;
        float2 q = z < 0 ? r.xy : r.wz, m = max(abs(z) - h.y + q, 0), x = h.x - q + sqrt(max(q * q - m * m, 0));
        o += (gs((p.x + x.x) / k) - gs((p.x - x.y) / k)) * exp(-y * y / (2 * s * s)) * t;
    }
    return saturate(o / (s * 2.5066));
}

float4 ov(float4 a, float4 b) { return a + b * (1 - a.a); }
float4 pm(float4 a) { return float4(a.rgb * a.a, a.a); }

float4 ps(V v) : SV_Target {
    float2 p = v.u, h = sz.xy * .5;
    float q = p.x < 0 ? (p.y < 0 ? r.x : r.w) : (p.y < 0 ? r.y : r.z);
    float d = sd(p, h, q, 2 + rs.w * 2.5);
    float s = g.w, oo = sz.w, oi = sz.w - sz.z;
    if (g.z < 0) {
        float2 u = p + c2.xy;
        q = u.x < 0 ? (u.y < 0 ? r.x : r.w) : (u.y < 0 ? r.y : r.z);
        float a = swatch(p, h, s) * saturate(sd(u, h, q, 2 + rs.w * 2.5) - oo + 1.5) * c.a * rs.z;
        if (a < .002) discard;
        return float4(c.rgb, a + (h1(v.p.xy) - .5) / 255);
    }
    float4 f = 0;
    if (gl.x > 0) {
        float2 e = 0;
        if (gl.x > 1) e = (float2(h1(v.p.xy), h1(v.p.yx + 71)) - .5) * gl.z * 10 * st.x;
        float3 b = t0.SampleLevel(s0, (v.p.xy + e) / rs.xy, 0).rgb;
        if (gl.x > 1) {
            b = lerp(dot(b, float3(.2126, .7152, .0722)), b, gl.w);
            b += (h1(v.p.xy + 13) - .5) * gl.z * .12;
            b += exp(-abs(d + st.x) / st.x) * .22 * saturate(.65 - p.y / sz.y);
        }
        f = float4(saturate(b), 1);
    }
    float4 a = pm(c);
    if (g.z > 0) {
        float2 e = p - (st.yz - .5) * sz.xy;
        float t = dot(p, g.xy) / dot(abs(g.xy), sz.xy) + .5;
        if (g.z > 1.5) t = 1 - smoothstep(0, 1, length(e) / max(st.w * max(sz.x, sz.y), 1));
        if (g.z > 2.5) t = 1 - smoothstep(0, 1, abs(dot(e, g.xy)) / max(st.w * max(sz.x, sz.y), 1));
        if (g.z > 3.5) {
            float2 u = (p / st.x) / max(st.w * 400, 1) + st.yz * 7;
            float2 w = float2(fb(u * 2), fb(u * 2 + 5.2));
            t = pow(saturate(1 - abs(fb(u * float2(1.4, 3) + w * 3.2) * 2 - 1) * 1.6), 2.4);
        }
        a = lerp(a, pm(c2), saturate(t));
    }
    f = ov(a * gl.y, f);
    if (im.z > 0) {
        float2 u = p / sz.xy * im.xy + .5;
        float4 i = t1.Sample(s0, u) * im.z;
        if (im.w > 0 && any(u != saturate(u))) i = 0;
        if (ti.a > 0) i = float4(ti.rgb, 1) * i.a * ti.a;
        f = ov(i, f);
    }
    float lt = 0;
    if (li.w + lc.w > 0) lt = 1 - smoothstep(0, 1, length(p - (li.xy - .5) * sz.xy) / max(li.z * max(sz.x, sz.y), 1));
    if (lc.w > 0) f = ov(float4(lc.rgb, 1) * lt * lt * lc.w * f.a, f);
    if (oo > 0) f *= cv(d, s);
    float k = sz.z > 0 ? (1 - cv(d - oi, s)) : 0;
    f = ov(pm(sc) * k, f);
    if (li.w > 0) f = ov(float4(lc.rgb, 1) * saturate(li.w * lt) * (1 - cv(d - oo + max(sz.z, st.x), s)), f);
    f *= cv(d - oo, s) * rs.z;
    if (f.a < .0005) discard;
    return float4(f.rgb / f.a + (h1(v.p.xy) - .5) / 255, f.a);
}
)";

bool init(ID3D11Device* d, ID3D11DeviceContext* c) {
    dv = d;
    cx = c;
    auto cp = [](const char* e, const char* t) {
        ComPtr<ID3DBlob> b, r;
        if (FAILED(D3DCompile(hs, strlen(hs), 0, 0, 0, e, t, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &b, &r)) && r) OutputDebugStringA((char*)r->GetBufferPointer());
        return b;
    };
    auto a = cp("vs", "vs_4_0"), b = cp("ps", "ps_4_0"), e = cp("pb", "ps_4_0");
    if (!a || !b || !e) return false;
    D3D11_BUFFER_DESC bd{sizeof(Shader), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE};
    D3D11_SAMPLER_DESC sd{D3D11_FILTER_MIN_MAG_MIP_LINEAR, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP, 0, 1, D3D11_COMPARISON_NEVER, {}, 0, D3D11_FLOAT32_MAX};
    D3D11_RASTERIZER_DESC rd{D3D11_FILL_SOLID, D3D11_CULL_NONE};
    rd.DepthClipEnable = TRUE;
    return SUCCEEDED(d->CreateVertexShader(a->GetBufferPointer(), a->GetBufferSize(), 0, &vs)) &&
           SUCCEEDED(d->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), 0, &ps)) &&
           SUCCEEDED(d->CreatePixelShader(e->GetBufferPointer(), e->GetBufferSize(), 0, &pb)) &&
           SUCCEEDED(d->CreateBuffer(&bd, 0, &cb)) &&
           SUCCEEDED(d->CreateSamplerState(&sd, &sm)) &&
           SUCCEEDED(d->CreateRasterizerState(&rd, &ra));
}

void release() {
    rts.clear();
    ra.Reset();
    sm.Reset();
    cb.Reset();
    pb.Reset();
    ps.Reset();
    vs.Reset();
    cx.Reset();
    dv.Reset();
}

bool tex(Asset& m) {
    HRESULT co = CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    bool ok = [&] {
        ComPtr<IWICImagingFactory> f;
        ComPtr<IWICStream> s;
        ComPtr<IWICBitmapDecoder> d;
        ComPtr<IWICBitmapFrameDecode> r;
        ComPtr<IWICFormatConverter> c;
        ComPtr<IWICBitmapSource> o;
        UINT w, h;
        if (m.b.empty() || FAILED(CoCreateInstance(CLSID_WICImagingFactory, 0, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f)))) return false;
        if (FAILED(f->CreateStream(&s)) || FAILED(s->InitializeFromMemory(m.b.data(), (DWORD)m.b.size()))) return false;
        if (FAILED(f->CreateDecoderFromStream(s.Get(), 0, WICDecodeMetadataCacheOnDemand, &d)) || FAILED(d->GetFrame(0, &r))) return false;
        if (FAILED(f->CreateFormatConverter(&c)) || FAILED(c->Initialize(r.Get(), GUID_WICPixelFormat32bppPRGBA, WICBitmapDitherTypeNone, 0, 0, WICBitmapPaletteTypeCustom))) return false;
        if (FAILED(c->GetSize(&w, &h)) || !w || !h) return false;
        o = c;
        if (std::max(w, h) > 4096) {
            float k = 4096.f / std::max(w, h);
            w = std::max(1u, (UINT)(w * k));
            h = std::max(1u, (UINT)(h * k));
            ComPtr<IWICBitmapScaler> z;
            if (FAILED(f->CreateBitmapScaler(&z)) || FAILED(z->Initialize(c.Get(), w, h, WICBitmapInterpolationModeFant))) return false;
            o = z;
        }
        std::vector<BYTE> p((size_t)w * h * 4);
        if (FAILED(o->CopyPixels(0, w * 4, (UINT)p.size(), p.data()))) return false;
        D3D11_TEXTURE2D_DESC t{w, h, 0, 1, DXGI_FORMAT_R8G8B8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, D3D11_RESOURCE_MISC_GENERATE_MIPS};
        ComPtr<ID3D11Texture2D> x;
        if (FAILED(dv->CreateTexture2D(&t, 0, &x)) || FAILED(dv->CreateShaderResourceView(x.Get(), 0, &m.v))) return false;
        cx->UpdateSubresource(x.Get(), 0, 0, p.data(), w * 4, 0);
        cx->GenerateMips(m.v.Get());
        m.w = w;
        m.h = h;
        return true;
    }();
    if (SUCCEEDED(co)) CoUninitialize();
    return ok;
}

static Target* get(int k, int w, int h, DXGI_FORMAT f, bool m) {
    for (auto& r : rts)
        if (r.k == k && r.w == w && r.h == h && r.f == f) {
            r.u = fn;
            return &r;
        }
    Target r;
    r.k = k, r.w = w, r.h = h, r.f = f, r.u = fn;
    D3D11_TEXTURE2D_DESC t{(UINT)w, (UINT)h, m ? 0u : 1u, 1, f, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, m ? (UINT)D3D11_RESOURCE_MISC_GENERATE_MIPS : 0u};
    if (FAILED(dv->CreateTexture2D(&t, 0, &r.t)) || FAILED(dv->CreateShaderResourceView(r.t.Get(), 0, &r.s)) || FAILED(dv->CreateRenderTargetView(r.t.Get(), 0, &r.r))) return 0;
    r.t->GetDesc(&t);
    r.m = t.MipLevels;
    rts.push_back(r);
    return &rts.back();
}

static void put(const Shader& c) {
    D3D11_MAPPED_SUBRESOURCE m;
    if (SUCCEEDED(cx->Map(cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) {
        memcpy(m.pData, &c, sizeof c);
        cx->Unmap(cb.Get(), 0);
    }
    cx->PSSetConstantBuffers(10, 1, cb.GetAddressOf());
    cx->PSSetSamplers(10, 1, sm.GetAddressOf());
}

static ID3D11ShaderResourceView* blur(ID3D11ShaderResourceView* v, int k, int w, int h, int l, float sx, float sy) {
    l = std::max(l, (int)floorf(log2f(std::max(std::max(sx, sy), 1.f) / 4)));
    while (l > 0 && (std::min(w, h) >> l) < 4) l--;
    w = std::max(1, w >> l);
    h = std::max(1, h >> l);
    float z = 1.f / (1 << l);
    ID3D11ShaderResourceView* n[2]{};
    cx->VSSetShader(vs.Get(), 0, 0);
    cx->GSSetShader(0, 0, 0);
    cx->PSSetShader(pb.Get(), 0, 0);
    cx->IASetInputLayout(0);
    cx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    cx->OMSetBlendState(0, 0, ~0u);
    cx->RSSetState(ra.Get());
    D3D11_VIEWPORT p{0, 0, (float)w, (float)h, 0, 1};
    cx->RSSetViewports(1, &p);
    for (int i = 0; i < 2; i++) {
        auto r = get(k + i, w, h, DXGI_FORMAT_R16G16B16A16_FLOAT, false);
        if (!r) return 0;
        Shader c{};
        c.sz[i] = 1.f / (i ? h : w);
        c.sz[2] = (i ? sy : sx) * z;
        c.sz[3] = i ? 0.f : (float)l;
        put(c);
        cx->PSSetShaderResources(10, 2, n);
        cx->OMSetRenderTargets(1, r->r.GetAddressOf(), 0);
        cx->PSSetShaderResources(10, 1, &v);
        cx->Draw(3, 0);
        v = r->s.Get();
    }
    cx->PSSetShaderResources(10, 2, n);
    return v;
}

static void pre(const ImDrawList*, const ImDrawCmd* m) {
    auto& p = *(Pass*)m->UserCallbackData;
    ID3D11RenderTargetView* o[8]{};
    ComPtr<ID3D11DepthStencilView> z;
    cx->OMGetRenderTargets(8, o, &z);
    sr[0] = 0;
    sr[1] = p.v;
    if (p.c.gl[0] > 0 && o[0]) {
        ComPtr<ID3D11Resource> s;
        ComPtr<ID3D11Texture2D> t;
        D3D11_TEXTURE2D_DESC d;
        D3D11_RENDER_TARGET_VIEW_DESC v;
        o[0]->GetResource(&s);
        o[0]->GetDesc(&v);
        if (SUCCEEDED(s.As(&t))) {
            t->GetDesc(&d);
            if (auto r = get(0, d.Width, d.Height, v.Format, true)) {
                if (d.SampleDesc.Count > 1) cx->ResolveSubresource(r->t.Get(), 0, t.Get(), 0, v.Format);
                else cx->CopySubresourceRegion(r->t.Get(), 0, 0, 0, 0, t.Get(), 0, 0);
                cx->GenerateMips(r->s.Get());
                auto b = r->s;
                sr[0] = p.bs > .1f ? blur(b.Get(), 1, d.Width, d.Height, 0, p.bs, p.bs) : b.Get();
            }
        }
    }
    if (p.v && p.ix > .1f)
        if (auto b = blur(p.v, 3, p.w, p.h, p.l, p.ix, p.iy)) sr[1] = b;
    cx->OMSetRenderTargets(8, o, z.Get());
    for (auto i : o)
        if (i) i->Release();
}

static void bnd(const ImDrawList*, const ImDrawCmd* m) {
    auto c = ((Pass*)m->UserCallbackData)->c;
    if (!sr[0]) c.gl[0] = 0;
    ComPtr<ID3D11RenderTargetView> o;
    cx->OMGetRenderTargets(1, &o, 0);
    if (o) {
        ComPtr<ID3D11Resource> s;
        ComPtr<ID3D11Texture2D> t;
        D3D11_TEXTURE2D_DESC d;
        o->GetResource(&s);
        if (SUCCEEDED(s.As(&t))) {
            t->GetDesc(&d);
            c.rs[0] = (float)d.Width;
            c.rs[1] = (float)d.Height;
        }
    }
    put(c);
    cx->PSSetShader(ps.Get(), 0, 0);
    cx->PSSetShaderResources(10, 2, sr);
}

void one(ImDrawList* l, const Element& f, const std::vector<Asset>& is, ImVec2 o, float s, bool dr) {
    if (!f.visible || f.w <= 0 || f.h <= 0) return;
    Pass p{};
    Shader& c = p.c;
    float w = f.w * s, h = f.h * s, mr = std::min(w, h) / 2;
    float sw = f.border ? f.strokeWidth * s : 0, oo = f.strokePosition == 2 ? sw : f.strokePosition == 1 ? sw / 2 : 0;
    float a = f.angle * 3.14159265f / 180, lb = f.blur * s / 2;
    c.sz[0] = w, c.sz[1] = h, c.sz[2] = sw, c.sz[3] = oo;
    for (int i = 0; i < 4; i++) c.r[i] = f.rounded ? std::min(f.radius[f.linked ? 0 : i] * s * (1 + .528f * f.squircle), mr) : 0;
    memcpy(c.c, f.fill, 16);
    memcpy(c.c2, f.fill2, 16);
    memcpy(c.sc, f.stroke, 16);
    c.g[0] = cosf(a), c.g[1] = sinf(a), c.g[2] = (float)f.gradient, c.g[3] = lb;
    if (dr) {
        float t = f.rotation * 3.14159265f / 180;
        c.g[2] = -1;
        c.c2[0] = (f.shadowX * cosf(t) + f.shadowY * sinf(t)) * s, c.c2[1] = (f.shadowY * cosf(t) - f.shadowX * sinf(t)) * s;
    }
    c.gl[0] = (float)f.glass, c.gl[1] = f.glass ? f.glassTint : 1, c.gl[2] = f.glassGrain, c.gl[3] = f.glassSaturation;
    c.rs[2] = f.opacity, c.rs[3] = f.squircle;
    c.st[0] = s, c.st[1] = f.gradientX, c.st[2] = f.gradientY, c.st[3] = f.gradientSize;
    c.li[0] = f.shineX, c.li[1] = f.shineY, c.li[2] = f.shineSize, c.li[3] = f.shine * f.shineColor[3];
    memcpy(c.lc, f.shineColor, 12);
    c.lc[3] = f.shineGlow * f.shineColor[3];
    memcpy(c.ti, f.tint, 16);
    p.bs = f.glassBlur * s / 2;
    if (f.image >= 0 && f.image < (int)is.size() && is[f.image].v) {
        auto& m = is[f.image];
        float k = (float)m.w / m.h * h / w, x = 1, y = 1;
        if (f.imageFit == 0) k > 1 ? x = 1 / k : y = k;
        if (f.imageFit == 1) k > 1 ? y = k : x = 1 / k;
        c.im[0] = x, c.im[1] = y, c.im[2] = f.imageOpacity, c.im[3] = f.imageFit == 1;
        float b = f.imageBlur * s / 2, tx = m.w * x / w, ty = m.h * y / h;
        b = sqrtf(b * b + lb * lb);
        p.v = m.v.Get(), p.w = m.w, p.h = m.h;
        p.ix = b * tx, p.iy = b * ty;
        p.l = std::max(0, (int)floorf(log2f(std::max(std::min(tx, ty), 1.f))));
    }
    float e = oo + lb * 3 + 2;
    ImVec2 q(o.x + f.x * s, o.y + f.y * s);
#if IMGUI_VERSION_NUM >= 19280
    auto rst = ImGui::GetPlatformIO().DrawCallback_ResetRenderState;
#else
    auto rst = ImDrawCallback_ResetRenderState;
#endif
    if (f.glass || p.ix > .1f) {
        l->AddCallback(pre, &p, sizeof p);
        l->AddCallback(rst, 0);
    } else
        l->AddCallback([](const ImDrawList*, const ImDrawCmd* m) { sr[0] = 0, sr[1] = ((Pass*)m->UserCallbackData)->v; }, &p, sizeof p);
    l->AddCallback(bnd, &p, sizeof p);
    l->PrimReserve(6, 4);
    l->PrimRectUV({q.x - e, q.y - e}, {q.x + w + e, q.y + h + e}, {-w / 2 - e, -h / 2 - e}, {w / 2 + e, h / 2 + e}, ~0u);
    if (f.rotation) {
        float x = cosf(f.rotation * 3.14159265f / 180), y = sinf(f.rotation * 3.14159265f / 180);
        for (int i = 1; i < 5; i++) {
            auto& v = l->VtxBuffer[l->VtxBuffer.Size - i];
            v.pos = {q.x + w / 2 + v.uv.x * x - v.uv.y * y, q.y + h / 2 + v.uv.x * y + v.uv.y * x};
        }
    }
    l->AddCallback(rst, 0);
}

void box(ImDrawList* l, const Element& f, const std::vector<Asset>& is, ImVec2 o, float s) {
    if (f.shadow > 0) {
        Element b = f;
        b.x += f.shadowX, b.y += f.shadowY, b.blur = f.shadow, b.gradient = b.glass = 0, b.image = -1, b.shine = b.shineGlow = 0;
        memcpy(b.fill, f.shadowColor, 16);
        one(l, b, is, o, s, true);
    }
    one(l, f, is, o, s);
}

void cleanTargets() { rts.erase(std::remove_if(rts.begin(), rts.end(), [](Target& r) { return fn - r.u > 8; }), rts.end()); }
}
