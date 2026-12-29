#include "draw.h"

namespace ui {
void Draw::swatch(const Element& f, int p, int k, float x, float y, float a) {
    float* v = value(f, p);
    int n = f.id * 64 + k;
    bool c = hit(n, x - 20, y - 7, 20, 14);
    float g[4] = {.6f, .6f, .6f, 1};
    Element q = shape(x - 20, y - 7, 20, 14, g, a, std::min(d.th.radius, 4.f), 0, d.th.line, a * 2), u;
    q = styled(pSwatch, q, q, 0, hovered() ? 1.f : 0.f);
    record(pSwatch, q.x, q.y, q.w, q.h);
    u = q, u.border = 0, u.gradient = 0, u.shine = 0;
    memcpy(u.fill, g, 16);
    box(l, u, st.assets, o, s);
    float e = std::max(2.f, q.h / 3.5f), in = q.radius[0] * .3f;
    l->PushClipRect(pos(q.x + in, q.y + in), pos(q.x + q.w - in, q.y + q.h - in), true);
    for (int i = 0; i * e < q.w; i++)
        for (int j = i % 2; j * e < q.h; j += 2) l->AddRectFilled(pos(q.x + i * e, q.y + j * e), pos(q.x + i * e + e, q.y + j * e + e), IM_COL32(205, 205, 205, (int)(255 * a)));
    l->PopClipRect();
    memcpy(q.fill, v, 16);
    q.fill[3] *= a, q.gradient = 0, q.shadow = 0;
    box(l, q, st.assets, o, s);
    if (lv && pop(n, c, 230)) {
        ImGui::SetNextItemWidth(218 * s);
        ImGui::ColorPicker4("##c", v, ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoSmallPreview | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_DisplayHex);
        ImGui::EndPopup();
        fin();
    }
}

void Draw::color(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    drawText(pLabel, f.x, y, font(th.textSize, 0, th.text, a), v);
    swatch(f, f.bind, 4, f.x + f.w, y, a);
}
}
