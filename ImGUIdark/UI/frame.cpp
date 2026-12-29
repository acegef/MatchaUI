#include "draw.h"

namespace ui {
void applyPart(Element& b, const Element& o, unsigned long long m, float t) {
    if (t < .004f) return;
    if (m >> pfg & 1 && o.gradient && !b.gradient) memcpy(b.fill2, b.fill, 16), b.angle = o.angle, b.gradientX = o.gradientX, b.gradientY = o.gradientY, b.gradientSize = o.gradientSize;
    if (m >> pfs & 1 && o.border && !b.border) b.border = 1, memcpy(b.stroke, o.stroke, 12), b.stroke[3] = 0, b.strokeWidth = o.strokeWidth > 0 ? o.strokeWidth : 1;
    for (int i = 0; i < pfn; i++) {
        if (!(m >> i & 1)) continue;
        auto& e = fields[i];
        auto p = (char*)&b + e.o;
        auto q = (const char*)&o + e.o;
        if (e.t) {
            if (t > .5f || (i == pfg && o.gradient)) memcpy(p, q, e.c * 4);
            continue;
        }
        auto x = (float*)p;
        auto y = (const float*)q;
        for (int j = 0; j < e.c; j++) x[j] = i < 4 ? (i < 2 ? x[j] + y[j] * t : y[j] > 0 ? x[j] + (y[j] - x[j]) * t : x[j]) : x[j] + (y[j] - x[j]) * t;
    }
    if (m >> pfr & 1) b.rounded = 1;
}

void begin(Doc& d, State& st) {
    fn++;
    st.hits.clear();
    st.boxes.clear();
    st.pressed2.clear();
    st.events.clear();
    findRegions(d, st);
    cleanTargets();
}

void frame(Doc& d, State& st, ImVec2 o, float s) {
    if (!st.capture && !ImGui::GetIO().WantTextInput)
        for (auto& f : d.elements) {
            auto p = setting(d, f.bind), k = setting(d, f.keyBind);
            if (f.kind != kToggle || !f.hasKey || !p || !k || !k->v[0]) continue;
            bool h = keyDown((int)k->v[0]);
            bool& w = st.keyDown[k->id];
            if (k->v[1] ? h != w : h && !w) p->v[0] = k->v[1] ? h : !p->v[0];
            w = h;
        }
    if (d.th.menuKey) {
        bool h = keyDown(d.th.menuKey);
        bool& w = st.keyDown[-1];
        if (h && !w && !st.capture) st.shown = !st.shown;
        w = h;
    }
    begin(d, st);
    int n = (int)d.elements.size();
    for (int i = 0, j; i < n; i = j) {
        for (j = i + 1; j < n && d.elements[j].parent; j++) {}
        auto& f = d.elements[i];
        if ((!st.shown && !f.alwaysShow && f.kind != kToast) || !visible(d, st, f)) continue;
        auto p = st.offset[f.id];
        ImVec2 q(o.x + p.x * s, o.y + p.y * s);
        float x = f.x, y = f.y, z = f.x + f.w, w = f.y + f.h;
        for (int k = i + 1; k < j; k++) {
            auto& e = d.elements[k];
            if (!visible(d, st, e) || regionOf(d, st, e)) continue;
            x = std::min(x, e.x), y = std::min(y, e.y), z = std::max(z, e.x + e.w), w = std::max(w, e.y + e.h);
        }
        ImGui::SetNextWindowPos({q.x + x * s, q.y + y * s});
        ImGui::SetNextWindowSize({(z - x) * s, (w - y) * s});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, {1, 1});
        bool u = f.kind == kToast || f.kind == kKeybinds || (j == i + 1 && f.kind < kButton);
        for (int k = i; k < j; k++) u |= f.kind == kFrame && !st.shown && f.alwaysShow;
        ImGui::Begin(("ui" + std::to_string(f.id)).c_str(), 0, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoNav | (u ? ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing : 0));
        ImGui::PopStyleVar(3);
        auto l = ImGui::GetWindowDrawList();
        l->PushClipRectFullScreen();
        Draw{l, d, st, q, s, true, 0, 0, {}}.run(i, j);
        l->PopClipRect();
        ImGui::End();
    }
    if (st.splitId) split(d, st);
}

void Draw::widget(Element& f, float q) {
    auto& th = d.th;
    const float* ac = f.colorMode == 3 ? f.color : th.accent;
    float a = f.opacity, y = f.y + f.h / 2;
    auto v = f.kind == kDropdown || f.kind == kToggle || f.kind == kCode || f.kind == kLog ? std::string() : labelOf(d, f);
    if (f.uppercase)
        for (auto& c : v) c = (char)toupper((unsigned char)c < 128 ? c : c);
    const float* tc = f.colorMode == 3 ? f.color : f.colorMode == 2 ? th.accent : f.colorMode == 1 ? th.muted : th.text;
    Info i{ac, tc, a, y, st.hover[f.id], st.active[f.id], st.press[f.id], v};
    switch (f.kind) {
    case kText: text(f, i); break;
    case kIcon: icon(f, i); break;
    case kLine: line(f, i); break;
    case kSection: section(f, i); break;
    case kButton: button(f, i); break;
    case kToggle: toggle(f, ac); break;
    case kSlider: case kRange: slider(f, ac); break;
    case kDropdown: dropdown(f, a); break;
    case kInput: input(f, i); break;
    case kKeybind: keybind(f, i); break;
    case kColor: color(f, i); break;
    case kKeybinds: keybinds(f); break;
    case kFiles: files(f); break;
    case kCode: code(f); break;
    case kLog: log(f); break;
    case kSplitter: splitter(f, i); break;
    case kToast: toast(f, i, q); break;
    }
}

void Draw::pickParts(const Element& f) {
    cf = &f;
    ci = 0;
    ov.clear();
    for (int t = 0; t < 2; t++)
        for (auto& e : d.parts)
            if (t ? e.ow == f.id : !e.ow && (e.kind < 0 || e.kind == f.kind)) ov.push_back(&e);
}

void Draw::run(int a, int b) {
    for (int j = a; j < b && lv; j++) {
        auto& f = d.elements[j];
        if (f.kind != kDragbar || !visible(d, st, f)) continue;
        pickParts(f);
        hit(f.id * 64, f.x, f.y, f.w, f.h, true);
        if (!ImGui::IsItemActive()) continue;
        auto m = ImGui::GetIO().MouseDelta;
        auto& p = st.offset[d.elements[a].id];
        p.x += m.x / s, p.y += m.y / s;
    }
    for (auto& [k, g] : st.regions) {
        int j = (int)(g.f - d.elements.data());
        if (j < a || j >= b) continue;
        scroll(k, g.x, g.y, g.w, g.h, g.m);
    }
    std::vector<std::pair<int, Element>> q;
    for (int j = a; j <= b; j++) {
        while (!q.empty() && q.back().first <= j) {
            one(l, q.back().second, st.assets, o, s);
            q.pop_back();
        }
        if (j == b) break;
        Element f = d.elements[j];
        float tq = 0;
        if (f.kind == kDragbar || !visible(d, st, d.elements[j])) continue;
        if (f.kind == kToast && !toastTime(f, tq)) continue;
        if (f.kind == kKeybinds) f.h = keybindsHeight(f);
        if (disabled(d, f)) f.opacity *= .45f;
        pickParts(f);
        auto g = regionOf(d, st, d.elements[j]);
        auto oo = o;
        if (g) {
            float y = scrollY(d, st, d.elements[j]);
            if (f.y - y > g->y + g->h || f.y + f.h - y < g->y) continue;
            clip(g->x - 40, g->y, g->w + 80, g->h - 6);
            o.y -= y * s;
        }
        bool bx = f.kind == kFrame || f.kind == kSection || f.kind == kSidebar || f.kind == kTabs || f.kind == kButton || f.kind == kKeybinds || f.kind == kToast || f.kind == kFiles || f.kind == kCode || f.kind == kLog;
        bool cl = f.kind == kButton || f.action || *f.event;
        bool own = f.kind == kToggle || f.kind == kSlider || f.kind == kRange || f.kind == kDropdown || f.kind == kInput || f.kind == kKeybind || f.kind == kColor || f.kind == kSidebar || f.kind == kTabs || f.kind == kFiles || f.kind == kCode || f.kind == kSplitter;
        if (!own) {
            bool hs = cl || *f.tooltip || std::any_of(ov.begin(), ov.end(), [](const Part* e) { return e->s == 2 || e->s == 3; });
            int k = f.id * 64;
            if (hs && hit(k, f.x, f.y, f.w, f.h, f.kind == kFrame) && cl) {
                if (f.kind == kButton) value(f, f.bind)[0] = 1;
                click(f);
            }
            bool h = hs && hovered();
            if (h && cl) ImGui::SetMouseCursor(f.hand ? ImGuiMouseCursor_Hand : ImGuiMouseCursor_Arrow);
            if (h && *f.tooltip) ImGui::SetTooltip("%s", f.tooltip);
            st.press[f.id] = hs ? pressed(k + 3) : 0;
            st.hover[f.id] = anim(k + 1, h ? 1.f : 0.f);
            st.active[f.id] = anim(k + 2, isOn(f) ? 1.f : 0.f);
        }
        if (bx) {
            Element e = f;
            if (f.kind == kSection && !f.header) e.y += headerHeight(f), e.h -= headerHeight(f);
            float hv = st.hover[f.id], pr = st.press[f.id];
            if (d.th.accentGradient && f.kind == kButton && f.accentFill) memcpy(e.fill, d.th.accent, 16), memcpy(e.fill2, d.th.accent2, 16), e.gradient = 1, e.angle = d.th.accentAngle;
            e = styled(pBox, e, e, st.active[f.id], hv, pr);
            record(pBox, e.x, e.y, e.w, e.h);
            if (f.kind == kFrame && e.border && !e.rotation) {
                int n = j + 1;
                for (; n < b; n++) {
                    auto p = find(d, d.elements[n].parent);
                    while (p && p != &d.elements[j]) p = find(d, p->parent);
                    if (!p) break;
                }
                if (n > j + 1) {
                    Element h = e;
                    h.gradient = h.glass = 0, h.image = -1, h.fill[3] = 0, h.shineGlow = 0, h.shadow = 0;
                    q.push_back({n, h});
                    e.border = 0, e.shine = e.shineGlow > 0 ? e.shine : 0;
                }
            }
            if (e.visible && (e.fill[3] > 0 || e.gradient || e.border || e.glass || e.image >= 0 || e.shadow > 0 || e.shineGlow > 0)) box(l, e, st.assets, o, s);
            if (f.kind == kButton && !std::any_of(ov.begin(), ov.end(), [](const Part* v) { return v->p == pBox && v->s == 2; })) {
                float w[4] = {1, 1, 1, 1};
                Element t = shape(e.x, e.y, e.w, e.h, w, hv * (.07f + .07f * pr), 0);
                memcpy(t.radius, e.radius, 16);
                t.rounded = e.rounded, t.linked = e.linked, t.squircle = e.squircle, t.rotation = e.rotation;
                if (hv > .01f) box(l, t, st.assets, o, s);
            }
        }
        if (f.kind == kSidebar || f.kind == kTabs) tabs(f);
        else widget(f, tq);
        if (g) unclip();
        o = oo;
    }
    for (auto& [k, g] : st.regions) {
        int j = (int)(g.f - d.elements.data());
        if (j < a || j >= b || g.m <= 0) continue;
        pickParts(*g.f);
        bar(k, g.x + g.w - 7, g.y, g.h, g.m, 1);
    }
    cf = 0;
}
}
