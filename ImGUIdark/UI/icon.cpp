#include "draw.h"

namespace ui {
void Draw::rawIcon(int g, float x, float y, const Element& r) {
    if (!g) return;
    auto f = st.uiFont[g >> 16 ? 3 : 2];
    float z = r.fontSize * s;
    auto t = utf8(g & 0xFFFF);
    auto w = f->CalcTextSizeA(z, FLT_MAX, 0, t.c_str());
    auto p = pos(x, y);
    int v = l->VtxBuffer.Size;
    l->AddText(f, z, {p.x, p.y - w.y / 2}, col(r.color, r.opacity), t.c_str());
    if (r.rotation) rot(v, {p.x + w.x / 2, p.y}, r.rotation);
}

float Draw::drawIcon(int p, int g, float x, float y, const Element& a, const Element& b, float e, float h, float pr) {
    Element r = styled(p, a, b, e, h, pr);
    if (r.icon) g = r.icon;
    if (!r.visible || (!g && r.image < 0)) return 0;
    x += r.x - a.x + (a.fontSize - r.fontSize) / 2, y += r.y - a.y;
    record(p, x, y - r.fontSize / 2, r.fontSize, r.fontSize);
    if (r.image >= 0) {
        Element f = r;
        f.x = x, f.y = y - r.fontSize / 2, f.w = f.h = r.fontSize, f.fill[3] = 0, f.gradient = f.border = f.glass = 0, f.shadow = 0, f.imageFit = 1, f.rounded = 0;
        one(l, f, st.assets, o, s);
    } else
        rawIcon(g, x, y, r);
    return r.fontSize;
}

float Draw::drawIcon(int p, int g, float x, float y, float z, const float* c, float a, float h) {
    Element f = font(z, 0, c, a);
    return drawIcon(p, g, x, y, f, f, 0, h);
}

void Draw::icon(const Element& f, const Info& wi) {
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    Element t = font(f.fontSize, 0, tc, a);
    t.rotation = f.rotation + f.iconRotation, t.image = f.image, t.imageOpacity = f.imageOpacity, t.shine = 0;
    memcpy(t.tint, f.tint, 16);
    drawIcon(pIcon, f.icon, f.x + (f.w - f.fontSize) * f.align / 2, y, t, t, on, hv, pr);
}
}
