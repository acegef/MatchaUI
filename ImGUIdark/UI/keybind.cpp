#include "draw.h"

namespace ui {
float Draw::keyBox(const Element& f, int p, int k, float x, float y, float a) {
    float* v = value(f, p);
    int n = f.id * 64 + k;
    bool c = st.capture == n;
    auto z = c ? std::string("...") : d.th.lowerKeys ? keyLower((int)*v) : keyName((int)*v);
    Element t = font(d.th.textSize - 1.5f, 0, c ? d.th.accent : d.th.text, a);
    float r = t.fontSize / 2 + 4, w = textWidth(styled(pValue, t, t), z) + 16;
    Element b = shape(0, 0, w, 1, d.th.control, 1);
    w = styled(pKey, b, b).w;
    if (hit(n, x - w, y - r, w, r * 2)) st.capture = n, st.arm = 0;
    bool h = hovered();
    if (h && f.kind == kToggle && ImGui::IsMouseClicked(1)) v[1] = !v[1];
    if (h && f.kind == kToggle && !c) ImGui::SetTooltip("%s - right click to change", v[1] ? "Hold" : "Toggle");
    control(pKey, x - w, y - r, w, r * 2, a, h || c ? 1.f : 0);
    drawText(pValue, x - w / 2, y, t, z, .5f);
    if (c && lv) {
        int g = 0;
        for (int j = 4; j < 255 && !g; j++)
            if ((GetAsyncKeyState(j) & 0x8000) && (j < 0x10 || j > 0x12)) g = j;
        if (!st.arm) st.arm = !g;
        else if (g || ImGui::IsMouseClicked(0)) {
            if (g) *v = g == VK_ESCAPE ? 0.f : (float)g, st.keyDown[p] = true;
            st.capture = 0;
        }
    }
    return w;
}

void Draw::keybinds(const Element& f) {
    auto& th = d.th;
    float y = f.y + 17;
    drawIcon(pIcon, f.icon, f.x + 13, y, 14, th.muted, f.opacity);
    drawText(pTitle, f.x + (f.icon ? 35 : 13), y, font(th.textSize - .5f, 1, th.text, f.opacity), labelOf(d, f));
    drawLine(pLine, f.x, f.y + 34, f.w, 1, th.line, f.opacity);
    y = f.y + 52;
    for (auto& e : d.elements) {
        if (e.kind != kToggle || !e.hasKey) continue;
        float* v = value(e, e.keyBind);
        if (!v[0]) continue;
        float on = value(e, e.bind)[0] ? 1.f : 0.f, q = th.textSize - 1.5f;
        Element t0 = font(q, 0, th.muted, f.opacity), t1 = font(q, 0, th.text, f.opacity);
        drawText(pLabel, f.x + 14, y, t0, t1, on, 0, labelOf(d, e));
        float w = drawText(pKey, f.x + f.w - 14, y, t0, t1, on, 0, d.th.lowerKeys ? keyLower((int)v[0]) : keyName((int)v[0]), 1);
        drawText(pValue, f.x + f.w - 23 - w, y, font(q - 1, 0, th.muted, f.opacity * .6f), v[1] ? "hold" : "toggle", 1);
        y += 24;
    }
}

float Draw::keybindsHeight(const Element& f) {
    int n = 0;
    for (auto& e : d.elements) n += e.kind == kToggle && e.hasKey && value(e, e.keyBind)[0];
    return 44 + std::max(n, 1) * 24.f - (n ? 0 : 20);
}

void Draw::keybind(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    drawText(pLabel, f.x, y, font(th.textSize, 0, th.text, a), v);
    keyBox(f, f.bind, 3, f.x + f.w, y, a);
}
}
