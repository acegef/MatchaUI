#include "draw.h"

namespace ui {
void Draw::item(const Element& f, const Item& e, bool on, float x, float y, float w, float h, const float* ac) {
    auto& th = d.th;
    ci = e.id;
    bool vt = f.kind == kSidebar;
    if (hit(e.id + (1 << 20), x, y, w, h)) {
        if (st.openTab[f.id] != e.id) st.events.push_back({f.name, e.name, f.id});
        st.openTab[f.id] = e.id;
    }
    float hv = anim(e.id * 64 + 8, hovered() ? 1.f : 0.f), g = pressed(e.id * 64 + 9), k = anim(e.id * 64 + 7, on ? 1.f : 0.f), a = f.opacity, X = x, W0 = w;
    bool hh = hovered();
    int v = f.highlight ? f.highlight : vt ? 1 : 2;
    bool im = e.icon && f.labels == 1, tm = !im;
    float fz = f.titleSize ? f.titleSize : vt ? th.textSize : th.textSize - .5f, z = f.iconSize ? f.iconSize : im ? std::clamp(h * .42f, 14.f, 22.f) : vt ? th.textSize + 1.5f : th.textSize;
    if (im && vt && w > h) X = x + (w - h) / 2, W0 = h;
    Element p = shape(X, y, W0, h, th.text, v != 5 ? a * .04f * hv * (1 - k) : 0, f.itemRadius), q = p;
    if (v == 1 || v == 4 || v == 6) q = shape(X, y, W0, h, th.text, a * .1f, f.itemRadius, 0, v == 4 ? th.text : 0, a * .25f);
    if (v == 3) q = shape(X, y, W0, h, ac, a, f.itemRadius, th.gradient);
    drawBox(pItem, p, q, k, hv, g);
    auto oc = v == 3 ? th.onAccent : th.text;
    Element t0 = font(fz, 0, th.muted, a * (1 + hv * .4f)), t1 = font(fz, 0, oc, a), i0 = font(z, 0, th.muted, a), i1 = font(z, 0, v == 3 ? th.onAccent : im && v != 5 ? th.text : ac, a);
    t0.color[3] = std::min(1.f, t0.color[3]);
    bool ic = e.icon && f.labels != 2;
    float n0 = tm ? textWidth(styled(pItemLabel, t0, t1, k, hv), e.name) : 0, n = n0 + (ic ? z + (tm ? 9 : 0) : 0), u = vt && tm ? x + (f.itemPadding != 9 ? f.itemPadding : 11) : X + (W0 - n) / 2;
    float ux = u;
    if (f.labels == 3 && !on) n0 = 0;
    if (f.labels == 3 && !on && ic) ux = X + (W0 - z) / 2;
    if (ic) drawIcon(pItemIcon, e.icon, ux, y + h / 2, i0, i1, k, hv, g);
    if (tm && (f.labels != 3 || on)) drawText(pItemLabel, u + (ic ? z + 9 : 0), y + h / 2, t0, t1, k, hv, e.name);
    if (hh && (im || (f.labels == 3 && !on))) ImGui::SetTooltip("%s", e.name);
    if (k > .01f) {
        if (v == 2) {
            if (vt) drawBox(pIndicator, shape(x, y + h / 2 - h * .3f * k, 2, h * .6f * k, ac, a, 1));
            else if (f.equal) drawBox(pIndicator, shape(x, y + h - 2, w, 2, ac, a * k, 0));
            else drawBox(pIndicator, shape(u + n / 2 * (1 - k), y + h - 2, n * k, 2, ac, a, 1));
        }
        if (v == 6) drawBox(pIndicator, shape(x, y, w, 2, ac, a * k, 0));
    }
    st.hits.push_back({f.id, e.id, x, y, w, h});
    ci = 0;
}

float Draw::itemWidth(const Element& f, const Item& e, float h, bool on) {
    if (f.kind == kTabs && e.icon && (f.labels == 1 || (f.labels == 3 && !on))) return h;
    Element t = font(f.titleSize ? f.titleSize : d.th.textSize - .5f, 0, d.th.text, 1);
    ci = e.id;
    float w = (f.labels == 1 ? 0 : textWidth(styled(pItemLabel, t, t, on), e.name)) + (e.icon && f.labels != 2 ? (f.iconSize ? f.iconSize : d.th.textSize) + 9 : 0) + f.itemPadding * 2;
    ci = 0;
    return w;
}

void Draw::tabs(const Element& f) {
    int a = openTabOf(d, st, f), n = 0;
    auto tl = labelOf(d, f);
    auto& th = d.th;
    const float* ac = f.colorMode == 3 ? f.color : th.accent;
    long long key = (long long)f.id << 32 | 0x7fffffff;
    std::vector<Item*> v;
    if (f.kind == kSidebar) {
        float x = f.x + 8, w = f.w - 16, y = f.y + 12, h = f.itemSize ? f.itemSize : 32;
        if (!tl.empty() || f.icon) {
            if (f.labels == 1) drawIcon(pLogo, f.icon, f.x + f.w / 2 - 12, f.y + 34, 24, ac, f.opacity), y = f.y + 66;
            else {
                drawIcon(pLogo, f.icon, x + 7, f.y + 28, 18, ac, f.opacity);
                drawText(pTitle, x + (f.icon ? 35 : 7), f.y + 28, font(th.textSize + 2.5f, 1, th.text, f.opacity), tl);
                y = f.y + 52;
            }
            if (f.titleLine) underline(f, x, w, y - 14 + f.lineGap, th.line, f.opacity * 1.5f), y += f.lineGap + f.lineSpace + f.lineThickness - 17;
        }
        if (f.start > 0) y = f.y + f.start;
        const char* q = "";
        if (f.search && f.labels != 1) {
            auto& e = st.typed[f.id];
            float u = f.y + f.h - 40;
            control(pSearch, x, u, w, 30, f.opacity, 0);
            drawIcon(pIcon, 0xE721, x + 10, u + 15, 13, th.muted, f.opacity);
            edit(f, e.data(), "Search...", x + 32, u, w - 40, 30);
            q = e.data();
        }
        float m = 0, H = f.y + f.h - (f.search && f.labels != 1 ? 48 : 8) - y;
        for (auto& e : d.items) {
            if (e.ow != f.id) continue;
            if (*q && !contains(e.name, q) && std::none_of(d.elements.begin(), d.elements.end(), [&](Element& g) { return inPage(d, g, e.id) && contains(labelOf(d, g), q); })) continue;
            v.push_back(&e);
            m += h + f.gap + (*e.category && f.labels != 1 ? 26 : 0);
        }
        m -= f.gap + H;
        float sv = scroll(key, f.x, y, f.w, H, m);
        if (m > 0) clip(f.x, y, f.w, H);
        float u = y - sv;
        for (auto e : v) {
            if (*e->category && f.labels != 1) {
                drawText(pCategory, x + 8, u + 13, font(th.textSize - 1.5f, 0, th.muted, f.opacity), e->category);
                u += 26;
            }
            item(f, *e, e->id == a, x, u, w, h, ac);
            u += h + f.gap;
        }
        if (m > 0) {
            unclip();
            bar(key, f.x + f.w - 5, y, H, m, f.opacity);
        }
        if (f.edgeLine) drawLine(pEdge, f.side == 1 ? f.x : f.x + f.w - 1, f.y, 1, f.h, th.line, f.opacity);
        return;
    }
    float c = f.y + f.h / 2, x = f.x + (f.start > 0 ? f.start : f.inset > 0 ? f.inset : 16 - f.itemPadding), z = f.x + f.w - (f.inset > 0 ? f.inset : 7);
    if (f.equal && f.inset <= 0 && f.start <= 0) x = f.x, z = f.x + f.w;
    if (f.header && tl.empty())
        if (auto p = find(d, f.tabs))
            for (auto& e : d.items)
                if (e.ow == p->id && e.id == f.tab) tl = e.name;
    if (!tl.empty() || f.icon) {
        x = f.x + 16;
        if (f.icon) drawIcon(pLogo, f.icon, x, c, 17, ac, f.opacity), x += 25;
        x += drawText(pTitle, x, c, font(th.textSize + 1, 1, th.text, f.opacity), tl) + 14;
        if (!f.icon) drawLine(pLine, x, c - 8, 1, 16, th.line, f.opacity * 2), x += 14;
        x += f.itemPadding > 9 ? 0 : 14 - f.itemPadding;
    }
    if (f.edgeLine) drawLine(pEdge, f.x, f.side == 4 ? f.y : f.y + f.h - 1, f.w, 1, th.line, f.opacity);
    float m = -f.gap, h = f.itemSize ? f.itemSize : f.h - f.inset * 2;
    std::vector<float> ws;
    for (auto& e : d.items)
        if (e.ow == f.id) {
            v.push_back(&e);
            float w = itemWidth(f, e, h, e.id == a);
            ws.push_back(f.labels == 3 ? anim(e.id * 64 + 11, w) : w);
            m += ws.back() + f.gap, n++;
        }
    float A0 = z - x;
    if (!f.equal && m > A0 + .5f) x += 14, z -= 14, A0 = std::max(1.f, z - x);
    if (f.equal && n) {
        m = A0;
        for (auto& e : ws) e = (A0 - f.gap * (n - 1)) / n;
    }
    if (m < A0) x += (A0 - m) * f.align / 2;
    float sv = scroll(key, x, f.y, A0, f.h, m - A0);
    if (m > A0 + .5f) clip(x, f.y, A0, f.h);
    float u = x - sv;
    for (int j = 0; j < n; j++) {
        item(f, *v[j], v[j]->id == a, u, c - h / 2, ws[j], h, ac);
        if (f.equal && f.edgeLine && j) drawLine(pLine, u - f.gap / 2, c - h / 4, 1, h / 2, th.line, f.opacity * 1.5f);
        u += ws[j] + f.gap;
    }
    if (m > A0 + .5f) {
        unclip();
        if (sv > 1) drawText(pArrow, x - 11, c, font(16, 1, th.text, f.opacity), "\xE2\x80\xB9");
        if (sv < m - A0 - 1) drawText(pArrow, z + 4, c, font(16, 1, th.text, f.opacity), "\xE2\x80\xBA");
    }
}
}
