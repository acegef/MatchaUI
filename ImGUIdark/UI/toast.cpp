#include "draw.h"

namespace ui {
bool Draw::toastTime(Element& f, float& q) {
    q = .6f;
    if (!lv) return true;
    double n = ImGui::GetTime(), v = n - st.toasts.try_emplace(f.id, n).first->second;
    q = 1 - (float)v / std::max(.1f, f.duration);
    if (q <= 0) return false;
    float a = std::min(1.f, std::min((float)v * 5, (f.duration - (float)v) * 5));
    f.opacity *= a;
    f.x += (1 - a) * 24;
    return true;
}

void Draw::toast(const Element& f, const Info& wi, float q) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    drawIcon(pIcon, f.icon, f.x + 14, y - 1, 16, ac, a);
    drawText(pTitle, f.x + (f.icon ? 42 : 14), y - 9, font(th.textSize - .5f, 0, th.text, a), lv && !st.toastTitle.empty() ? st.toastTitle : v);
    drawText(pMessage, f.x + (f.icon ? 42 : 14), y + 8, font(th.textSize - 1.5f, 0, th.muted, a), lv && !st.toastTitle.empty() ? st.toastText : expand(d, f.hint));
    drawBox(pTrack, shape(f.x + 12, f.y + f.h - 5, f.w - 24, 2, th.text, a * .08f, 1));
    drawBox(pFill, shape(f.x + 12, f.y + f.h - 5, (f.w - 24) * q, 2, ac, a, 1));
}
}
