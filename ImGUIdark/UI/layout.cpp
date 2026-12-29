#include "draw.h"

namespace ui {
Element* find(Doc& d, int id) {
    if (id)
        for (auto& f : d.elements)
            if (f.id == id) return &f;
    return 0;
}

Setting* setting(Doc& d, int id) {
    if (id)
        for (auto& p : d.settings)
            if (p.id == id) return &p;
    return 0;
}

int openTabOf(Doc& d, State& st, const Element& f) {
    auto i = st.openTab.find(f.id);
    int a = 0, w = i == st.openTab.end() ? f.open : i->second;
    for (auto& t : d.items)
        if (t.ow == f.id) {
            if (t.id == w) return w;
            if (!a) a = t.id;
        }
    return a;
}

bool pageOpen(Doc& d, State& st, const Element& f, int n) {
    auto t = n > 16 ? 0 : find(d, f.tabs);
    return !t || (openTabOf(d, st, *t) == f.tab && pageOpen(d, st, *t, n + 1));
}

bool disabled(Doc& d, const Element& f) {
    auto p = setting(d, f.enabledWhen);
    return p && !p->v[0];
}

bool visible(Doc& d, State& st, const Element& f, int n) {
    auto v = setting(d, f.visibleWhen);
    if (!f.visible || (v && !v->v[0]) || (f.popup && !st.popups[f.id]) || !pageOpen(d, st, f)) return false;
    auto p = n > 32 ? 0 : find(d, f.parent);
    return !p || visible(d, st, *p, n + 1);
}

bool sameLevel(Doc& d, const Element& n, const Element& f) {
    int t = f.tabs, i = f.tab;
    for (int k = 0; k < 16; k++) {
        if (n.tabs == t && n.tab == i) return true;
        auto e = find(d, t);
        if (!e) return !n.tabs;
        t = e->tabs, i = e->tab;
    }
    return false;
}

bool inPage(Doc& d, const Element& f, int i) {
    auto e = &f;
    for (int n = 0; e && n < 32; n++) {
        auto t = e;
        for (int k = 0; t && k < 16; k++) {
            if (t->tab == i) return true;
            t = find(d, t->tabs);
        }
        e = find(d, e->parent);
    }
    return false;
}

float headerHeight(const Element& f) {
    if (f.kind != kSection || f.header == 2) return 0;
    float z = std::max(0.f, f.titleSize - 14);
    if (f.titleLine && !f.linePosition) return (f.header ? 13 : 22) + z + f.lineGap + f.lineSpace + f.lineThickness;
    return (f.header ? 28 : 36) + z;
}

int styleOr(int a, int b) { return a ? a : b; }

float rowHeight(const Doc& d, const Element& f) {
    float h = d.th.rowHeight;
    switch (f.kind) {
    case kText: return f.wrap ? 0 : f.fontSize + 10;
    case kIcon: return f.fontSize + 8;
    case kLine: return 9;
    case kToggle: case kKeybind: case kColor: return h;
    case kSplitter: return 0;
    case kSlider: case kRange: return styleOr(f.look, d.th.slider) == 4 ? h + 6 : styleOr(f.look, d.th.slider) == 6 ? 43 : h + 14;
    case kDropdown: return styleOr(f.look, d.th.dropdown) == 2 ? h + 4 : f.oneLine ? h : h + 26;
    case kInput: return f.oneLine ? h : h + 26;
    }
    return 0;
}

bool scrolls(Doc& d, const Element& f) {
    auto p = find(d, f.parent);
    return f.kind == kSection && f.side < 3 && p && p->kind == kFrame;
}

void shift(Doc& d, int i, float x, float y) {
    if (!x && !y) return;
    std::vector<int> in{d.elements[i].id};
    d.elements[i].x += x, d.elements[i].y += y;
    for (size_t j = i + 1; j < d.elements.size(); j++) {
        auto& e = d.elements[j];
        if (std::find(in.begin(), in.end(), e.parent) == in.end()) break;
        e.x += x, e.y += y;
        in.push_back(e.id);
    }
}

int dockRank(const Element& f) { return f.kind == kFrame && f.dock ? 0 : f.kind == kSidebar && f.side < 2 ? 1 : f.kind == kTabs && f.side != 3 ? 2 : 3; }

void area(Doc& d, const Element& p, const Element& f, float& l, float& r, float& t, float& b) {
    l = p.x, r = p.x + p.w, t = p.y, b = p.y + p.h;
    int k = dockRank(f);
    bool s = false;
    for (auto& n : d.elements) {
        if (&n == &f) s = true;
        int q = dockRank(n);
        if (n.parent != p.id || !n.visible || &n == &f || q > 2 || q > k || (q == k && s) || !sameLevel(d, n, f)) continue;
        float m = q ? 0 : n.dockMargin;
        int o = q == 0 ? n.dock : q == 1 ? 3 + n.side : n.side == 4 ? 2 : 1;
        if (o == 1) t = n.y + n.h + m;
        if (o == 2) b = n.y - m;
        if (o == 3) l = n.x + n.w + m;
        if (o == 4) r = n.x - m;
    }
}

void corners(const Element& p, Element& f) {
    f.rounded = p.rounded, f.linked = 0, f.squircle = p.squircle;
    bool l = f.x < p.x + 1, t = f.y < p.y + 1, r = f.x + f.w > p.x + p.w - 1, b = f.y + f.h > p.y + p.h - 1, v[4] = {l && t, r && t, r && b, l && b};
    for (int j = 0; j < 4; j++) f.radius[j] = v[j] ? p.radius[p.linked ? 0 : j] : 0;
}

void layout(Doc& d) {
    for (auto& f : d.elements)
        if (float h = rowHeight(d, f)) f.h = h;
    for (auto& f : d.elements)
        if (f.kind == kSection) {
            float h = 0;
            for (auto& c : d.elements)
                if (c.parent == f.id && c.visible) h += c.h + f.gap;
            f.h = headerHeight(f) + f.padding * 2 - f.gap + std::max(h, 24.f);
        }
    std::map<std::array<int, 3>, std::array<float, 2>> col;
    std::vector<int> od;
    for (int k = 0; k < 4; k++)
        for (int i = 0; i < (int)d.elements.size(); i++)
            if (dockRank(d.elements[i]) == k) od.push_back(i);
    for (int g = 0; g < 2; g++) {
    col.clear();
    std::map<int, float> row;
    for (int i : od) {
        auto& f = d.elements[i];
        auto p = find(d, f.parent);
        if (!p) continue;
        float x = f.x, y = f.y, l, r, t, b;
        if (p->kind == kSection) {
            auto& v = row.try_emplace(p->id, p->y + headerHeight(*p) + p->padding).first->second;
            x = p->x + p->padding, y = v, f.w = std::max(10.f, p->w - p->padding * 2);
            if (f.visible) v += f.h + p->gap;
        } else if (f.kind == kFrame && f.dock) {
            area(d, *p, f, l, r, t, b);
            float m = f.dockMargin;
            if (f.dock < 3) x = l + m, f.w = std::max(4.f, r - l - m * 2), y = f.dock == 1 ? t + m : b - f.h - m;
            else y = t + m, f.h = std::max(4.f, b - t - m * 2), x = f.dock == 3 ? l + m : r - f.w - m;
        } else if (f.kind == kSidebar && f.side < 2) {
            area(d, *p, f, l, r, t, b);
            x = f.side ? r - f.w : l, y = t, f.h = std::max(4.f, b - t);
        } else if (f.kind == kTabs && f.side != 3) {
            area(d, *p, f, l, r, t, b);
            x = l, y = f.side == 4 ? b - f.h : t, f.w = std::max(10.f, r - l);
        } else if (f.kind == kSection && f.side < 3) {
            area(d, *p, f, l, r, t, b);
            auto& v = col.try_emplace({p->id, f.tabs, f.tab}, std::array<float, 2>{t + p->pagePadding[1], t + p->pagePadding[1]}).first->second;
            float g = p->columnGap, m = l + p->pagePadding[0], c = std::max(10.f, (r - m - p->pagePadding[2] - g) / 2);
            if (f.side == 2) x = m, f.w = c * 2 + g, y = std::max(v[0], v[1]);
            else x = m + f.side * (c + g), f.w = c, y = v[f.side];
            if (f.visible) {
                if (f.side == 2) v[0] = v[1] = y + f.h + g;
                else v[f.side] = y + f.h + g;
            }
        }
        shift(d, i, x - f.x, y - f.y);
        if ((f.kind == kSidebar && f.side < 2) || (f.kind == kFrame && f.dock && !f.dockMargin)) corners(*p, f);
    }
    row.clear();
    }
}

long long regionKey(const Element& f) { return (long long)f.parent << 32 | (unsigned)f.tab; }

void findRegions(Doc& d, State& st) {
    st.regions.clear();
    for (auto& f : d.elements) {
        if (!scrolls(d, f) || !visible(d, st, f)) continue;
        auto& p = *find(d, f.parent);
        auto i = st.regions.find(regionKey(f));
        if (i == st.regions.end()) {
            float l, r, t, b;
            area(d, p, f, l, r, t, b);
            t += std::max(0.f, p.pagePadding[1] - 12);
            i = st.regions.insert({regionKey(f), {l, t, r - l, b - t, 0, &f}}).first;
        }
        auto& g = i->second;
        g.m = std::max(g.m, f.y + f.h + p.pagePadding[3] - g.y - g.h);
    }
    for (auto& [k, g] : st.regions) st.scrollTo[k] = std::clamp(st.scrollTo[k], 0.f, g.m);
}

float scrollY(Doc& d, State& st, const Element& f, int n) {
    auto p = find(d, f.parent);
    float y = p && n < 32 ? scrollY(d, st, *p, n + 1) : 0;
    if (!scrolls(d, f)) return y;
    auto i = st.scrollNow.find(regionKey(f));
    return i == st.scrollNow.end() ? y : y + i->second;
}

const Region* regionOf(Doc& d, State& st, const Element& f) {
    auto e = &f;
    for (int n = 0; e && n < 32; n++) {
        if (scrolls(d, *e)) {
            auto i = st.regions.find(regionKey(*e));
            return i == st.regions.end() || i->second.m <= 0 ? 0 : &i->second;
        }
        e = find(d, e->parent);
    }
    return 0;
}

int nextId(Doc& d) {
    int n = 0;
    for (auto& e : d.elements) n = std::max(n, e.id);
    for (auto& e : d.items) n = std::max(n, e.id);
    for (auto& e : d.settings) n = std::max(n, e.id);
    return n + 1;
}

void split(Doc& d, State& st) {
    auto f = find(d, st.splitId);
    st.splitId = 0;
    if (!f) return;
    bool vt = f->h > f->w;
    auto P = [&](Element& e) -> float& { return vt ? e.x : e.y; };
    auto L = [&](Element& e) -> float& { return vt ? e.w : e.h; };
    float m = vt ? st.splitMove.x : st.splitMove.y, p = P(*f), z = p + L(*f), nb = -1e9f, na = 1e9f;
    std::vector<Element*> b, a;
    for (auto& e : d.elements) {
        if (e.parent != f->parent || &e == f || e.kind == kDragbar || !visible(d, st, e)) continue;
        bool rz = e.kind == kFrame || e.kind == kCode || e.kind == kLog || e.kind == kFiles;
        float c = vt ? std::min(e.y + e.h, f->y + f->h) - std::max(e.y, f->y) : std::min(e.x + e.w, f->x + f->w) - std::max(e.x, f->x);
        if (c < 2 || (rz && P(e) <= p && P(e) + L(e) >= z)) continue;
        if (P(e) + L(e) <= p + 6) b.push_back(&e), nb = rz ? std::max(nb, P(e) + L(e)) : nb;
        else if (P(e) >= p - 2) a.push_back(&e), na = rz ? std::min(na, P(e)) : na;
    }
    auto rz = [](Element* e) { return e->kind == kFrame || e->kind == kCode || e->kind == kLog || e->kind == kFiles; };
    for (auto e : b)
        if (rz(e) && P(*e) + L(*e) > nb - 4) m = std::max(m, 60 - L(*e));
    for (auto e : a)
        if (rz(e) && P(*e) < na + 4) m = std::min(m, L(*e) - 40);
    for (auto e : b)
        if (rz(e) && P(*e) + L(*e) > nb - 4) L(*e) += m;
    for (auto e : a) {
        if (rz(e) && P(*e) < na + 4) L(*e) -= m;
        else if (P(*e) > na) continue;
        shift(d, (int)(e - d.elements.data()), vt ? m : 0, vt ? 0 : m);
    }
    P(*f) += m;
}
}
