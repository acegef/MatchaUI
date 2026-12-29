#include "draw.h"

namespace ui {
void loadFonts(Doc& d, State& st) {
    auto& a = *ImGui::GetIO().Fonts;
    static const char* n[][2] = {{"segoeui", "seguisb"}, {"tahoma", "tahomabd"}, {"verdana", "verdanab"}, {"arial", "arialbd"}, {"consola", "consolab"}, {"calibri", "calibrib"}, {"trebuc", "trebucbd"}, {"bahnschrift", "bahnschrift"}};
    auto& w = n[std::clamp(d.th.systemFont, 0, 7)];
    auto ld = [&](int i, const char* p) {
        ImFont* f = 0;
        if (i >= 0 && i < (int)st.assets.size()) {
            auto& b = st.assets[i].b;
            void* m = ImGui::MemAlloc(b.size());
            memcpy(m, b.data(), b.size());
            f = a.AddFontFromMemoryTTF(m, (int)b.size(), 15);
            st.fontScale[f] = st.assets[i].scale;
        }
        for (auto q : {p, "segoeui"}) {
            auto x = std::string("C:/Windows/Fonts/") + q + ".ttf";
            if (!f && GetFileAttributesA(x.c_str()) != INVALID_FILE_ATTRIBUTES) f = a.AddFontFromFileTTF(x.c_str(), 15);
        }
        return f ? f : a.AddFontDefault();
    };
    st.uiFont[0] = ld(d.th.font, w[0]);
    st.uiFont[1] = ld(d.th.boldFont >= 0 ? d.th.boldFont : d.th.font, w[1]);
    st.uiFont[2] = ld(-1, "segmdl2");
    if (!st.uiFont[3]) st.uiFont[3] = d.th.iconFont >= 0 ? ld(d.th.iconFont, "segmdl2") : st.uiFont[2];
    if (!st.uiFont[4]) st.uiFont[4] = ld(-1, "consola");
}

bool isFont(const std::vector<unsigned char>& v) { return v.size() > 64 && (!memcmp(v.data(), "\0\1\0\0", 4) || !memcmp(v.data(), "OTTO", 4) || !memcmp(v.data(), "true", 4) || !memcmp(v.data(), "ttcf", 4)); }

float fontScaleOf(const std::vector<unsigned char>& v) {
    auto u = [&](size_t i) { return i + 1 < v.size() ? (short)(v[i] << 8 | v[i + 1]) : 0; };
    float e = 0, h = 0;
    for (int i = 0; i < u(4) && 28 + i * 16 < (int)v.size(); i++) {
        size_t p = 12 + i * 16, o = (size_t)(unsigned short)u(p + 8) << 16 | (unsigned short)u(p + 10);
        if (!memcmp(&v[p], "head", 4)) e = (float)(unsigned short)u(o + 18);
        if (!memcmp(&v[p], "hhea", 4)) h = (float)(u(o + 4) - u(o + 6));
    }
    return e > 0 && h > 0 ? std::clamp(h / e / 1.33f, .5f, 3.f) : 1;
}

void* copyBytes(const std::vector<unsigned char>& v) { return memcpy(ImGui::MemAlloc(v.size()), v.data(), v.size()); }

ImFont* fontOf(State& st, int i, int b) {
    if (i >= 0 && i < (int)st.assets.size()) {
        if (st.fonts.size() < st.assets.size()) st.fonts.resize(st.assets.size());
        auto& f = st.fonts[i];
        if (!f) {
            auto& v = st.assets[i].b;
            if (isFont(v)) f = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(copyBytes(v), (int)v.size(), 15), st.fontScale[f] = st.assets[i].scale;
        }
        if (f) return f;
    }
    return st.uiFont[b ? 1 : 0];
}

ImFont* codeFontOf(State& st, int id, int fo, float k) {
    int q = (int)(k * 200) * 1000 + fo + 1;
    auto& f = st.codeFont[id];
    if (f[0] && st.codeSize[id] == q) return f[0];
    auto o = fo >= 0 ? fontOf(st, fo, 0) : st.uiFont[4] ? st.uiFont[4] : st.uiFont[0];
    ImFontConfig c;
    c.ExtraSizeScale = k;
    c.SizePixels = 20;
    c.GlyphMinAdvanceX = c.GlyphMaxAdvanceX = o->CalcTextSizeA(20, FLT_MAX, 0, "M").x * k;
    ImFont* r = 0;
    if (fo >= 0 && fo < (int)st.assets.size() && isFont(st.assets[fo].b)) r = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(copyBytes(st.assets[fo].b), (int)st.assets[fo].b.size(), 20, &c);
    else if (GetFileAttributesA("C:/Windows/Fonts/consola.ttf") != INVALID_FILE_ATTRIBUTES) r = ImGui::GetIO().Fonts->AddFontFromFileTTF("C:/Windows/Fonts/consola.ttf", 20, &c);
    st.codeSize[id] = q;
    return f[0] = r ? r : o;
}

void italic(ImDrawList* l, int v, float y) {
    for (int i = v; i < l->VtxBuffer.Size; i++) l->VtxBuffer[i].pos.x += (y - l->VtxBuffer[i].pos.y) * .2f;
}
}
