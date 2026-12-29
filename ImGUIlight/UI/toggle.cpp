#include "draw.h"

namespace ui {
void Draw::toggle(Element& f, const float* ac) {
    auto& th = d.th;
    float a = f.opacity, y = f.y + f.h / 2, x = f.x + f.w;
    auto v = labelOf(d, f);
    int k = f.id * 64, q = styleOr(f.look, th.toggle);
    float* p = value(f, f.bind);
    Element t0 = font(th.textSize, 0, th.muted, a), t1 = font(th.textSize, 0, th.text, a);
    float tx = textWidth(styled(pLabel, t0, t1, p[0]), v);
    if (q == 1) {
        if (hit(k, x - th.switchWidth, y - th.switchHeight / 2 - 1, th.switchWidth, th.switchHeight + 2)) p[0] = !p[0];
    } else if (hit(k, f.x, y - 9, q == 4 ? f.w : std::min(tx + 30, f.w - (f.hasKey ? 60 : 0) - (f.hasSwatch ? 30 : 0) - (f.gear ? 26 : 0)), 18)) p[0] = !p[0];
    float hv = anim(k + 2, hovered() ? 1.f : 0.f), pr = pressed(k + 9), e = anim(k + 1, p[0] ? 1.f : 0.f);
    for (int j = 0; j < 4; j++) t0.color[j] += (t1.color[j] - t0.color[j]) * hv * .5f;
    if (q == 1) {
        float r = std::min(th.switchRadius, th.switchHeight / 2), z = th.switchHeight - (th.switchHeight > 18 ? 6 : 5), g = (th.switchHeight - z) / 2, X = x - th.switchWidth;
        drawText(pLabel, f.x, y, t0, t1, e, hv, v);
        drawBox(pTrack, shape(X, y - th.switchHeight / 2, th.switchWidth, th.switchHeight, th.text, a * (.12f + hv * .05f), r, 0, th.line, a), shape(X, y - th.switchHeight / 2, th.switchWidth, th.switchHeight, ac, a, r, th.gradient), e, hv, pr);
        drawBox(pKnob, shape(X + g, y - z / 2, z, z, th.muted, a, std::max(0.f, r - g), 0, 0, 1, 2), shape(X + g + th.switchWidth - th.switchHeight, y - z / 2, z, z, th.knob, a, std::max(0.f, r - g), 0, 0, 1, 2), e, hv, pr);
        x -= th.switchWidth + 9;
    } else if (q == 4) {
        float r = std::min(f.itemRadius > 5 ? f.itemRadius : f.h / 2, f.h / 2);
        drawBox(pBadge, shape(f.x, f.y, f.w, f.h, th.text, a * .04f * hv, r), shape(f.x, f.y, f.w, f.h, th.text, a * .09f, r), e, hv, pr);
        float u = f.x + (f.w - tx - 14) / 2;
        drawBox(pFill, shape(u - 3, y - 6, 12, 12, ac, 0, 6), shape(u - 3, y - 6, 12, 12, ac, a * .25f, 6), e);
        drawBox(pDot, shape(u, y - 3, 6, 6, th.muted, a, 3), shape(u, y - 3, 6, 6, ac, a, 3), e, hv, pr);
        drawText(pLabel, u + 14, y, t0, t1, e, hv, v);
    } else {
        float z = q == 3 ? 9.f : 16.f, r = q == 3 ? 0 : std::min(th.radius, 5.f);
        Element b = drawBox(pField, shape(f.x, y - z / 2, z, z, th.text, a * (.07f + hv * .05f), r, 0, th.line, a * 1.5f), shape(f.x, y - z / 2, z, z, ac, a, r, th.gradient), e, hv, pr);
        if (q == 2 && e > .05f) {
            Element c = font(16, 0, th.onAccent, a * e);
            c = styled(pCheck, c, c, 0, hv);
            record(pCheck, b.x, b.y, b.w, b.h);
            float g = b.w / 16 * c.fontSize / 16, mx = b.x + b.w / 2, my = b.y + b.h / 2;
            if (c.icon || c.image >= 0) drawIcon(pCheck, 0, mx - c.fontSize / 2, my, font(16, 0, th.onAccent, a * e), font(16, 0, th.onAccent, a * e));
            else if (c.visible) {
                ImVec2 m[3] = {pos(mx - 3.8f * g, my + .2f * g), pos(mx - g, my + 3 * g), pos(mx + 4 * g, my - 3.2f * g)};
                l->AddPolyline(m, 3, col(c.color, c.opacity), 0, 1.8f * s * g);
            }
        }
        drawText(pLabel, f.x + z + (q == 3 ? 9 : 10), y, t0, t1, e, hv, v);
    }
    if (q == 4) return;
    if (f.hasKey) x -= keyBox(f, f.keyBind, 3, x, y, a) + 8;
    if (f.hasSwatch) swatch(f, f.swatchBind, 4, x, y, a), x -= 28;
    if (f.gear) {
        if (hit(k + 5, x - 16, y - 8, 16, 16)) click(f);
        drawIcon(pGear, 0xE713, x - 14, y, 13, hovered() ? th.text : th.muted, a, hovered() ? 1.f : 0.f);
    }
}
}
