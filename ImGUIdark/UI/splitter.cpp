#include "draw.h"

namespace ui {
void Draw::splitter(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    bool vt = f.h > f.w;
    int k = f.id * 64;
    hit(k, f.x, f.y, f.w, f.h);
    float g = anim(k + 1, hovered() || (lv && ImGui::IsItemActive()) ? 1.f : 0.f);
    if (hovered()) ImGui::SetMouseCursor(vt ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_ResizeNS);
    vt ? drawLine(pLine, f.x + f.w / 2, f.y, 1, f.h, th.line, a) : drawLine(pLine, f.x, y, f.w, 1, th.line, a);
    vt ? drawBox(pKnob, shape(f.x + f.w / 2 - 1.5f, y - 20, 3, 40, th.muted, a * (.6f + g * .4f), 1.5f), g) : drawBox(pKnob, shape(f.x + f.w / 2 - 24, y + 1, 48, 3, th.muted, a * (.6f + g * .4f), 1.5f), g);
    if (lv && ImGui::IsItemActive()) st.splitId = f.id, st.splitMove = {ImGui::GetIO().MouseDelta.x / s, ImGui::GetIO().MouseDelta.y / s};
}
}
