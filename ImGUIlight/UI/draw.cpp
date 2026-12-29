#include "draw.h"

namespace ui {
ImVec2 Draw::pos(float x, float y) { return {o.x + x * s, o.y + y * s}; }

ImU32 Draw::col(const float* c, float a, float k) { return ImGui::ColorConvertFloat4ToU32({std::min(1.f, c[0] * k), std::min(1.f, c[1] * k), std::min(1.f, c[2] * k), c[3] * a}); }

float Draw::anim(int k, float t) {
    if (!lv) return t;
    auto& v = st.anims.try_emplace(k, t).first->second;
    return v += (t - v) * std::min(1.f, ImGui::GetIO().DeltaTime * d.th.speed);
}

bool Draw::hit(int k, float x, float y, float w, float h, bool ol) {
    if (!lv) return false;
    ImGui::SetCursorScreenPos(pos(x, y));
    ImGui::PushID(k);
    if (ol) ImGui::SetNextItemAllowOverlap();
    ImGui::BeginDisabled(cf && disabled(d, *cf));
    bool r = ImGui::InvisibleButton("b", {std::max(1.f, w * s), std::max(1.f, h * s)});
    ImGui::EndDisabled();
    ImGui::PopID();
    return r;
}

bool Draw::hovered() { return lv && ImGui::IsItemHovered(); }

float Draw::pressed(int k) { return anim(k, lv && ImGui::IsItemActive() ? 1.f : 0.f); }

void Draw::clip(float x, float y, float w, float h) {
    if (lv) ImGui::PushClipRect(pos(x, y), pos(x + w, y + h), true);
    else l->PushClipRect(pos(x, y), pos(x + w, y + h), true);
}

void Draw::unclip() { lv ? ImGui::PopClipRect() : l->PopClipRect(); }

Element Draw::shape(float x, float y, float w, float h, const float* c, float a, float q, float g, const float* sc, float sa, float sh) {
    Element f;
    f.kind = kFrame, f.x = x, f.y = y, f.w = w, f.h = h, f.radius[0] = q, f.opacity = 1;
    for (int j = 0; j < 4; j++) f.fill[j] = j < 3 ? std::min(1.f, c[j] * (1 + g)) : c[3] * a, f.fill2[j] = j < 3 ? c[j] * (1 - g) : c[3] * a;
    f.gradient = g != 0;
    if (d.th.accentGradient && (c == d.th.accent)) {
        f.gradient = 1, f.angle = d.th.accentAngle;
        for (int j = 0; j < 4; j++) f.fill[j] = c[j] * (j < 3 ? 1 : a), f.fill2[j] = d.th.accent2[j] * (j < 3 ? 1 : a);
    }
    memcpy(f.stroke, sc ? sc : d.th.line, 16);
    f.border = sc != 0, f.strokeWidth = std::max(1.f, 1 / s);
    f.stroke[3] *= sa;
    f.shadow = sh, f.shadowY = roundf(sh / 3);
    f.shadowColor[3] = .45f * a;
    return f;
}

Element Draw::font(float z, int b, const float* c, float a, float g) {
    Element f;
    f.fontSize = z, f.bold = b, f.letterSpacing = g;
    memcpy(f.color, c, 16);
    f.color[3] *= a;
    if (cf) f.font = cf->font, f.italic = cf->italic;
    return f;
}

Element Draw::styled(int p, const Element& a, const Element& b, float e, float h, float g) {
    Element r = a;
    if (e > 0) applyPart(r, b, ~0ull ^ 3, e), r.x += (b.x - a.x) * e, r.y += (b.y - a.y) * e;
    if (!lv && cf && st.pi == cf->id) st.pressed2[p] = {a, b};
    if (ov.empty()) return r;
    float t[5] = {1, e, h, g, cf && disabled(d, *cf) ? 1.f : 0.f};
    if (!lv && cf && st.pi == cf->id && st.pp == p && st.ps) t[1] = t[2] = t[3] = t[4] = 0, t[st.ps] = 1;
    float w = r.w, z = r.h;
    for (int i = 0; i < 5; i++) {
        if (t[i] < .004f) continue;
        for (auto v : ov)
            if (v->p == p && v->s == i && (!v->it || v->it == ci)) applyPart(r, v->f, v->m, t[i]);
    }
    r.x += (w - r.w) / 2, r.y += (z - r.h) / 2;
    return r;
}

void Draw::record(int p, float x, float y, float w, float h) {
    if (!lv && cf) st.boxes.push_back({cf->id, ci, p, x, y, w, h});
}

Element Draw::drawBox(int p, const Element& a, const Element& b, float e, float h, float g) {
    Element r = styled(p, a, b, e, h, g);
    record(p, r.x, r.y, r.w, r.h);
    if (r.visible && r.w > 0 && r.h > 0 && (r.fill[3] > .003f || r.gradient || r.border || r.glass || r.image >= 0 || r.shadow > 0 || r.shine > 0)) box(l, r, st.assets, o, s);
    return r;
}

Element Draw::drawBox(int p, const Element& a, float h, float g) { return drawBox(p, a, a, 0, h, g); }

float Draw::fontPx(const Element& f) {
    auto i = st.fontScale.find(fontOf(st, f.font, f.bold));
    return f.fontSize * (i == st.fontScale.end() ? 1 : i->second);
}

void Draw::rot(int v, ImVec2 m, float a) {
    float c = cosf(a * 3.14159265f / 180), n = sinf(a * 3.14159265f / 180);
    for (int i = v; i < l->VtxBuffer.Size; i++) {
        auto& p = l->VtxBuffer[i].pos;
        float x = p.x - m.x, y = p.y - m.y;
        p = {m.x + x * c - y * n, m.y + x * n + y * c};
    }
}

Element Draw::controlBox(float x, float y, float w, float h, float a) { return shape(x, y, w, h, d.th.control, a, d.th.radius, d.th.gradient, d.th.line, a); }

Element Draw::brighten(Element f, float k) {
    for (int j = 0; j < 3; j++) f.fill[j] = std::min(1.f, f.fill[j] * k), f.fill2[j] = std::min(1.f, f.fill2[j] * k);
    return f;
}

void Draw::control(int p, float x, float y, float w, float h, float a, float v, float g) {
    Element f = controlBox(x, y, w, h, a);
    drawBox(p, brighten(f, 1 + v * .3f), v > 1 ? 1 : v, g);
}

float* Draw::value(const Element& f, int p) {
    auto v = setting(d, p);
    return v ? v->v : st.local[f.id * 4 + (p == 0 ? 0 : 1)].data();
}

bool Draw::pop(int k, bool go, float w) {
    ImGui::PushID(k);
    if (go) ImGui::OpenPopup("p");
    Element f = brighten(controlBox(0, 0, 1, 1, 1), 1.1f), t = font(d.th.textSize + .5f, 0, d.th.text, 1), n = shape(0, 0, 1, 1, d.th.accent, .3f, std::min(6.f, d.th.radius));
    f.radius[0] = std::min(8.f, d.th.radius + 1);
    for (int j = 0; j < 4; j++) f.stroke[j] = std::min(1.f, d.th.line[j] * 1.5f);
    f = styled(pPopup, f, f), t = styled(pOption, t, t), n = styled(pSelected, n, n);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, col(f.fill));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, col(d.th.control, 1, 1.5f));
    ImGui::PushStyleColor(ImGuiCol_Border, col(f.stroke));
    ImGui::PushStyleColor(ImGuiCol_Text, col(t.color));
    ImGui::PushStyleColor(ImGuiCol_Header, col(n.fill));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, col(n.fill, .75f));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, col(n.fill, 1.4f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {6 * s, 6 * s});
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, f.radius[0] * s);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {6 * s, 5 * s});
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {6 * s, 4 * s});
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, n.radius[0] * s);
    ImGui::PushStyleVar(ImGuiStyleVar_SelectableRounding, n.radius[0] * s);
    ImGui::PushFont(fontOf(st, t.font, t.bold), fontPx(t) * s);
    ImGui::SetNextWindowSize({w * s, 0});
    if (ImGui::BeginPopup("p", ImGuiWindowFlags_NoMove)) return true;
    fin();
    return false;
}

void Draw::fin() {
    ImGui::PopFont();
    ImGui::PopStyleVar(6);
    ImGui::PopStyleColor(7);
    ImGui::PopID();
}

void Draw::fire(const Element& f, const char* v) {
    auto p = setting(d, f.bind);
    st.events.push_back({*f.event ? f.event : p && f.kind == kButton ? p->name : f.name, v, f.id});
}
}
