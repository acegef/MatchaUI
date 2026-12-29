#include "app.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace ui {
static ImGuiContext* gc;
static std::vector<Setting> old;
static std::vector<std::pair<std::string, Handler>> handlers;
static std::vector<std::function<void(const std::string&, const std::string&)>> all;
static int action;

struct Use {
    ImGuiContext* o = ImGui::GetCurrentContext();
    Use() { ImGui::SetCurrentContext(gc); }
    ~Use() { ImGui::SetCurrentContext(o); }
};

static void sync(bool out) {
    for (size_t i = 0; i < vars.size(); i++) {
        auto& p = doc.settings[i];
        auto v = vars[i];
        if (p.t == 0) out ? (void)(*(std::string*)v = p.s) : (void)snprintf(p.s, 128, "%s", ((std::string*)v)->c_str());
        if (p.t == 1) out ? (void)(*(bool*)v = p.v[0] != 0) : (void)(p.v[0] = *(bool*)v);
        if (p.t == 2) out ? (void)(*(float*)v = p.v[0]) : (void)(p.v[0] = *(float*)v);
        if (p.t == 3) out ? memcpy(v, p.v, 8) : memcpy(p.v, v, 8);
        if (p.t == 4 || p.t == 6) out ? (void)(*(int*)v = (int)p.v[0]) : (void)(p.v[0] = (float)*(int*)v);
        if (p.t == 5) out ? memcpy(v, p.v, 16) : memcpy(p.v, v, 16);
        for (int n = 0; p.t == 7 && n < p.sl; n++)
            if (((bool*)v)[n] != isChosen(p, n)) out ? (void)(((bool*)v)[n] = !((bool*)v)[n]) : choose(p, n);
    }
}

static std::string str(const Setting& p) {
    char b[96];
    if (p.t == 0) return p.s;
    if (p.t == 1) return p.v[0] ? "1" : "0";
    if (p.t == 4 || p.t == 7) return chosenText(doc, p);
    if (p.t == 3) snprintf(b, 96, "%g,%g", p.v[0], p.v[1]);
    else if (p.t == 5) snprintf(b, 96, "%g,%g,%g,%g", p.v[0], p.v[1], p.v[2], p.v[3]);
    else snprintf(b, 96, "%g", p.v[0]);
    return b;
}

void on(const char* n, Handler f) { handlers.push_back({n, f}); }
void onAny(std::function<void(const std::string&, const std::string&)> f) { all.push_back(f); }

static void fire() {
    std::vector<Event> v;
    v.swap(st.events);
    for (size_t i = 0; i < old.size(); i++) {
        auto &a = old[i], &b = doc.settings[i];
        if (memcmp(a.v, b.v, 16) || strcmp(a.s, b.s)) v.push_back({b.name, str(b), b.id});
    }
    std::vector<std::string> bt;
    for (auto& f : doc.elements)
        if (auto p = f.kind == kButton ? setting(doc, f.bind) : 0) bt.push_back(p->name);
    for (auto& e : v) {
        if (e.v == "1" && std::find(bt.begin(), bt.end(), e.n) != bt.end()) continue;
        for (auto& h : handlers)
            if (h.first == e.n) h.second(e.v);
        for (auto& h : all) h(e.n, e.v);
    }
}

bool start(HWND h, ID3D11Device* d, ID3D11DeviceContext* c, void (*make)()) {
    if (gc) return true;
    if (!init(d, c)) return false;
    auto o = ImGui::GetCurrentContext();
    gc = ImGui::CreateContext();
    ImGui::SetCurrentContext(o);
    Use u;
    ImGui::GetIO().IniFilename = 0;
    ImGui_ImplWin32_Init(h);
    ImGui_ImplDX11_Init(d, c);
    make();
    finish();
    if (int i = asset("icons.ttf"); i >= 0) doc.th.iconFont = i, st.assets[i].scale = 1;
    for (auto& e : st.assets)
        if (!isFont(e.b)) tex(e);
    loadFonts(doc, st);
    return true;
}

void draw() {
    if (!gc) return;
    D3D11_VIEWPORT v{};
    UINT n = 1;
    cx->RSGetViewports(&n, &v);
    if (!n || v.Width < 1 || v.Height < 1) return;
    Use u;
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::GetIO().DisplaySize = {v.Width, v.Height};
    ImGui::NewFrame();
    float s = std::min(v.Width / 1920, v.Height / 1080);
    sync(false);
    old = doc.settings;
    frame(doc, st, {(v.Width - 1920 * s) / 2, (v.Height - 1080 * s) / 2}, s);
    sync(true);
    if (st.windowAction) st.shown = false, action = st.windowAction == 4 ? 2 : 1;
    st.windowAction = 0;
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    fire();
}

int windowAction() {
    int a = action;
    action = 0;
    return a;
}

bool input(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (!gc) return false;
    Use u;
    if (ImGui_ImplWin32_WndProcHandler(h, m, w, l)) return true;
    auto& io = ImGui::GetIO();
    return (m >= WM_MOUSEFIRST && m <= WM_MOUSELAST && io.WantCaptureMouse) || (m >= WM_KEYFIRST && m <= WM_KEYLAST && io.WantTextInput);
}

bool wantsMouse() {
    if (!gc) return false;
    Use u;
    return ImGui::GetIO().WantCaptureMouse;
}

void hover(int x, int y) {
    if (!gc) return;
    Use u;
    ImGui::GetIO().AddMousePosEvent((float)x, (float)y);
}

void stop() {
    if (!gc) return;
    auto o = ImGui::GetCurrentContext();
    ImGui::SetCurrentContext(gc);
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext(gc);
    ImGui::SetCurrentContext(o == gc ? 0 : o);
    gc = 0;
    handlers.clear(), all.clear(), old.clear(), vars.clear();
    st = {};
    doc = {};
    release();
    closeConsole();
}

float get(const char* n, int i) {
    sync(false);
    auto p = find(n);
    if (p && p->t == 7) return i >= 0 && isChosen(*p, i);
    return p && i >= 0 && i < 4 ? p->v[i] : 0;
}

void set(const char* n, int i, float v) {
    sync(false);
    auto p = find(n);
    if (p && p->t == 7) {
        if (i >= 0 && i < p->sl && isChosen(*p, i) != (v != 0)) choose(*p, i);
    } else if (p && i >= 0 && i < 4) p->v[i] = v;
    sync(true);
}

void show(bool v) { st.shown = v; }
bool shown() { return st.shown; }

void notify(const char* a, const char* b) {
    st.toastTitle = a, st.toastText = b;
    st.toasts.clear();
}

static Element* box(const char* n) {
    for (auto& f : doc.elements)
        if ((f.kind == kCode || f.kind == kLog) && !strcmp(f.name, n)) return &f;
    return 0;
}

Setting* find(const char* n) {
    for (auto& p : doc.settings)
        if (!strcmp(p.name, n)) return &p;
    return 0;
}

std::string text(const char* n) {
    sync(false);
    if (auto p = find(n)) return p->s;
    auto f = box(n);
    return f ? *codeOf(doc, st, *f) : "";
}

void setText(const char* n, const char* v) {
    sync(false);
    if (auto p = find(n)) snprintf(p->s, 128, "%s", v);
    else if (auto f = box(n)) *codeOf(doc, st, *f) = v;
    sync(true);
}

void words(const char* v) {
    std::string w;
    for (st.words.clear();; v++) {
        if (*v && *v != ' ' && *v != ',' && *v != '\n') w += *v;
        else if (!w.empty()) st.words.push_back(w), w.clear();
        if (!*v) break;
    }
}

void log(const char* n, const char* v, int lv) {
    auto f = box(n);
    if (!f) return;
    auto& l = st.logs[f->id];
    l.push_back({lv, v});
    if (l.size() > 500) l.erase(l.begin());
}

void clear(const char* n) {
    if (auto f = box(n)) st.logs[f->id].clear(), st.logClear[f->id] = true, *codeOf(doc, st, *f) = "";
}
}
