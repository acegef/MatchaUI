#include "draw.h"

namespace ui {
void Draw::edit(const Element& f, char* b, const char* h, float x, float y, float w, float hh) {
    Element t = font(d.th.textSize - .5f, 0, *b ? d.th.text : d.th.muted, f.opacity);
    if (!lv) {
        clip(x, y, w, hh);
        drawText(pValue, x, y + hh / 2, t, *b ? b : h);
        unclip();
        return;
    }
    t = styled(pValue, t, t);
    ImGui::PushID(f.id);
    ImGui::PushFont(fontOf(st, t.font, t.bold), fontPx(t) * s);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {0, std::max(0.f, (hh * s - ImGui::GetFontSize()) / 2)});
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, 0);
    ImGui::PushStyleColor(ImGuiCol_Text, col(*b ? t.color : d.th.text, f.opacity));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, col(d.th.muted, f.opacity));
    ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, col(d.th.accent, .5f));
    ImGui::SetCursorScreenPos(pos(x, y));
    ImGui::SetNextItemWidth(w * s);
    ImGui::InputTextWithHint("##e", h, b, 128);
    ImGui::PopStyleColor(4);
    ImGui::PopStyleVar(2);
    ImGui::PopFont();
    ImGui::PopID();
}

void Draw::input(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    auto p = setting(d, f.bind);
    char* e = p && !p->t ? p->s : st.typed[f.id].data();
    float w = f.oneLine && !v.empty() ? f.w * .55f : f.w, h = f.oneLine && v.empty() ? f.h : std::min(28.f, th.rowHeight - 2), u = f.oneLine ? y - h / 2 : f.y + 26, x = f.x + f.w;
    drawText(pLabel, f.x, f.oneLine ? y : f.y + 13, font(th.textSize, 0, th.text, a * .92f), v);
    control(pField, x - w, u, w, h, a, 0);
    float g = f.icon ? drawIcon(pIcon, f.icon, x - w + 10, u + h / 2, th.textSize, th.muted, a) + 8 : 0;
    edit(f, e, f.hint, x - w + 10 + g, u, w - 20 - g, h);
}
}
