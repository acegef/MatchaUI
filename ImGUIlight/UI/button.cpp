#include "draw.h"

namespace ui {
void Draw::click(const Element& f) {
    if (!lv) return;
    fire(f);
    if (f.action == 1 || (!f.action && f.opens)) {
        if (!find(d, f.opens)) return;
        auto e = &f;
        for (int n = 0; e->parent && n < 32; n++) e = find(d, e->parent);
        if (st.popups[f.opens] = !st.popups[f.opens]) st.offset[f.opens] = st.offset[e->id];
    }
    if (f.action == 2) openTab(f.actionTab);
    if (f.action == 3 || f.action == 4) st.windowAction = f.action;
    if (f.action == 5)
        if (auto p = setting(d, f.actionToggle)) p->v[0] = !p->v[0];
    if (f.action == 6)
        if (auto e = find(d, f.opens)) {
            if (e->kind == kLog) st.logs[e->id].clear(), st.logClear[e->id] = true;
            if (e->kind == kCode) *codeOf(d, st, *e) = "";
            if (e->kind == kInput)
                if (auto p = setting(d, e->bind)) *p->s = 0;
        }
}

void Draw::openTab(int i) {
    for (int n = 0; i && n < 8; n++) {
        int w = 0;
        for (auto& e : d.items)
            if (e.id == i) w = e.ow, st.openTab[w] = i;
        auto g = find(d, w);
        i = g ? g->tab : 0;
    }
}

bool Draw::isOn(const Element& f) {
    if (f.action == 2)
        for (auto& e : d.items)
            if (e.id == f.actionTab)
                if (auto g = find(d, e.ow)) return openTabOf(d, st, *g) == e.id;
    if (f.action == 5)
        if (auto p = setting(d, f.actionToggle)) return p->v[0] != 0;
    if (f.action == 1) return st.popups[f.opens];
    return false;
}

void Draw::button(const Element& f, const Info& wi) {
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    Element t = font(f.fontSize, f.bold, tc, a, f.letterSpacing);
    float iz = f.iconSize ? f.iconSize : f.fontSize, w = textWidth(styled(pLabel, t, t, on, hv, pr), v) + (f.icon ? iz + (v.empty() ? 0 : 8) : 0), p = f.x + (f.w - w) * (f.align == 1 ? .5f : f.align / 2.f) + (f.align == 0 ? 12 : f.align == 2 ? -12 : 0);
    Element i = t;
    i.fontSize = iz, i.rotation = f.iconRotation;
    drawIcon(pIcon, f.icon, p, y, i, i, on, hv, pr);
    drawText(pLabel, p + (f.icon ? iz + 8 : 0), y, t, t, on, hv, v);
}
}
