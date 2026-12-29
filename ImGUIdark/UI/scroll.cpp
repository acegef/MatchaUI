#include "draw.h"

namespace ui {
float Draw::scroll(long long k, float x, float y, float w, float h, float m) {
    auto &a = st.scrollTo[k], &b = st.scrollNow[k];
    ImVec2 q = st.wheelAt;
    float v = st.wheel;
    if (lv) {
        q = ImGui::GetIO().MousePos;
        q = {(q.x - o.x) / s, (q.y - o.y) / s};
        v = ImGui::IsWindowHovered() ? ImGui::GetIO().MouseWheel : 0;
    }
    if (v && m > 0 && q.x >= x && q.y >= y && q.x < x + w && q.y < y + h) a -= v * 60;
    a = std::clamp(a, 0.f, std::max(0.f, m));
    b = lv ? b + (a - b) * std::min(1.f, ImGui::GetIO().DeltaTime * 18) : a;
    if (fabsf(a - b) < .3f) b = a;
    return b;
}

void Draw::bar(long long k, float x, float y, float h, float m, float a) {
    float q = std::max(24.f, h * h / (h + m)), v = st.scrollNow[k];
    y += 4, h -= 8, q = std::min(q, h);
    float u = y + (h - q) * (m > 0 ? v / m : 0);
    hit((int)(k ^ k >> 32) ^ 0x5000000, x - 4, u, 11, q);
    bool g = lv && ImGui::IsItemActive(), e = hovered() || g;
    if (g && h > q) st.scrollTo[k] = st.scrollNow[k] = std::clamp(st.scrollTo[k] + ImGui::GetIO().MouseDelta.y / s * m / (h - q), 0.f, m);
    drawBox(pScrollbar, shape(x, u, 3, q, d.th.text, a * (e ? .4f : .18f), 1.5f), e ? 1.f : 0.f);
}
}
