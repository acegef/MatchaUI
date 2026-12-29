#include "draw.h"

namespace ui {
void Draw::slider(const Element& f, const float* ac) {
    auto& th = d.th;
    float* v = value(f, f.bind);
    int n = f.kind == kRange ? 2 : 1, k = f.id * 64, q = styleOr(f.look, th.slider);
    bool rw = q == 4;
    float x = f.x + (rw ? 2 : 6), w = std::max(1.f, f.w - (rw ? 4 : 12)), y = rw ? f.y + f.h - 2 : f.y + f.h - 10, m = std::max(1e-6f, f.max - f.min);
    bool br = q == 6;
    if (br) x = f.x, w = f.w;
    rw ? hit(k, f.x, f.y, f.w, f.h) : hit(k, f.x, y - 9, f.w, 18);
    float hv = anim(k + 2, hovered() ? 1.f : 0.f), pr = pressed(k + 3);
    if (lv && ImGui::IsItemActive()) {
        float z = std::clamp((ImGui::GetIO().MousePos.x - o.x) / s - x + (br ? 7 : 0), 0.f, w) / w * m + f.min, p = powf(10, (float)f.decimals);
        z = std::clamp(roundf(z * p) / p, f.min, f.max);
        if (ImGui::IsItemActivated()) st.splitter = n > 1 && (fabsf(z - v[1]) < fabsf(z - v[0]) || (v[0] == v[1] && z > v[0]));
        if (n == 1) v[0] = z;
        else v[st.splitter] = st.splitter ? std::max(z, v[0]) : std::min(z, v[1]);
    }
    auto e = number(v[0], f.decimals, f.unit);
    if (n > 1) e += " \xE2\x80\x93 " + number(v[1], f.decimals, f.unit);
    Element vt = font(th.textSize - 1.5f, 0, rw ? th.text : th.muted, f.opacity);
    float a = f.opacity, g = textWidth(styled(pValue, vt, vt, 0, hv), e), c[2], u = rw ? f.y + f.h / 2 - 1 : f.y + 13, pd = rw ? 8.f : 0;
    if (rw) drawBox(pRow, shape(f.x, f.y, f.w, f.h - 1, th.text, a * (.035f + .025f * hv), std::min(th.radius, 6.f)), hv, pr);
    drawText(pLabel, f.x + pd, u, font(th.textSize, 0, th.text, a * .92f), font(th.textSize, 0, th.text, a * .92f), 0, hv, labelOf(d, f));
    for (int j = 0; j < n; j++) c[j] = x + std::clamp((v[j] - f.min) / m, 0.f, 1.f) * w;
    if (br) {
        for (int j = 0; j < n; j++) c[j] = std::max(x + 7, c[j] - 7);
        float l0 = n > 1 ? c[0] - 7 : x;
        drawBox(pTrack, shape(x, y - 7, w, 14, th.text, a * .16f, 7), hv, pr);
        drawBox(pFill, shape(l0, y - 7, c[n - 1] + 7 - l0, 14, ac, a, 7, th.gradient), hv, pr);
        for (int j = 0; j < n; j++) drawBox(pKnob, shape(c[j] - 7, y - 7, 14, 14, th.sliderKnob, a, 7), hv, pr);
        vt = font(th.textSize - 1, 0, th.text, a), vt.border = 1, vt.strokeWidth = 1;
        const float k0[4] = {0, 0, 0, .75f};
        memcpy(vt.stroke, k0, 16);
        drawText(pValue, x + w / 2, y, vt, vt, 0, hv, e, .5f);
        return;
    }
    if (th.valueBadge && !rw) drawBox(pBadge, shape(f.x + f.w - g - 12, f.y + 13 - vt.fontSize * .75f, g + 12, vt.fontSize * 1.5f, th.control, a, std::min(th.radius, 6.f), th.gradient), hv);
    drawText(pValue, f.x + f.w - (rw ? 8 : th.valueBadge ? 6 : 0), u, vt, vt, 0, hv, e, 1);
    float h = rw || q == 2 ? 2.f : q == 3 ? 6.f : 4.f, r = q == 2 ? 0 : h / 2;
    if (!rw) drawBox(pTrack, shape(x, y - h / 2, w, h, th.text, a * .1f, r), hv, pr);
    drawBox(pFill, shape(n > 1 ? c[0] : x, y - h / 2, n > 1 ? c[1] - c[0] : c[0] - x, h, ac, a, r, q == 1 ? th.gradient : 0), hv, pr);
    for (int j = 0; j < n && !rw; j++) {
        Element b;
        if (q == 2) b = shape(c[j] - 5, y - 5, 10, 10, th.sliderKnob, a, 2);
        else if (q == 5) b = shape(c[j] - 2, y - 5, 4, 10, th.sliderKnob, a, 0);
        else if (q == 3) b = shape(c[j] - 7, y - 7, 14, 14, ac, a, 7, 0, 0, 1, 4);
        else b = shape(c[j] - 6, y - 6, 12, 12, th.sliderKnob, a, 6, 0, 0, 1, 4);
        drawBox(pKnob, b, hv, pr);
        if (q == 3) drawBox(pDot, shape(c[j] - 2.5f, y - 2.5f, 5, 5, th.control, a, 2.5f), hv, pr);
    }
}
}
