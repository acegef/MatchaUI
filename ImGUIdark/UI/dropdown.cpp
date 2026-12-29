#include "draw.h"

namespace ui {
void Draw::dropdown(Element& f, float a) {
    auto& th = d.th;
    int n = 0, k = f.id * 64;
    float* p = value(f, f.bind);
    auto m = setting(d, f.bind);
    bool mu = m && m->t == 7;
    std::string q = mu ? chosenText(d, *m) : "";
    for (auto& e : d.items)
        if (e.ow == f.id && n++ == (int)p[0] && !mu) q = e.name;
    bool rw = styleOr(f.look, th.dropdown) == 2, il = f.oneLine || rw;
    auto L = labelOf(d, f);
    float x = f.x + f.w, w = rw || (il && L.empty()) ? f.w : f.oneLine ? std::max(f.w * .36f, 110.f) : f.w, h = rw ? f.h - 1 : std::min(26.f, th.rowHeight - 2), u = il ? f.y + (f.h - h) / 2 : f.y + 27;
    drawText(pLabel, f.x + (rw ? 8 : 0), il ? f.y + f.h / 2 : f.y + 13, font(th.textSize, 0, th.text, a * .92f), L);
    bool c = hit(k, x - w, u, w, h);
    float hv = anim(k + 2, hovered() ? 1.f : 0.f), pr = pressed(k + 3);
    if (rw) drawBox(pRow, shape(x - w, u, w, h, th.text, a * (.035f + .025f * hv), std::min(th.radius, 6.f)), hv, pr);
    else control(pField, x - w, u, w, h, a, hv, pr);
    Element t = font(th.textSize - .5f, 0, th.text, a);
    drawText(pValue, rw ? x - 26 : x - w + 10, u + h / 2, t, t, 0, hv, q, rw ? 1.f : 0.f, w - 36);
    drawIcon(pArrow, 0xE70D, x - 19, u + h / 2, 9, th.muted, a, hv);
    if (!lv) return;
    if (c) ImGui::SetNextWindowPos(pos(x - w, u + h + 4));
    if (pop(k, c, w)) {
        n = 0;
        for (auto& e : d.items) {
            if (e.ow != f.id) continue;
            ImGui::PushID(n);
            if (ImGui::Selectable(e.name, mu ? isChosen(*m, n) : n == (int)p[0], mu ? ImGuiSelectableFlags_NoAutoClosePopups : 0)) {
                if (mu) choose(*m, n);
                else p[0] = (float)n;
            }
            ImGui::PopID();
            n++;
        }
        ImGui::EndPopup();
        fin();
    }
}
}
