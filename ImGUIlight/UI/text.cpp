#include "draw.h"

namespace ui {
float Draw::rawText(bool dr, float x, float y, const Element& f, ImU32 c, const std::string& v) {
    if (dr && f.border && f.strokeWidth > 0) {
        Element t = f;
        t.border = t.gradient = 0;
        std::string q = v;
        for (size_t i = 0; i < q.size();)
            if (int j = colorTagSize(&q[i], q.c_str() + q.size())) q.erase(i, j);
            else i++;
        for (int i = 0; i < 9; i++)
            if (i != 4) rawText(true, x + (i % 3 - 1) * f.strokeWidth, y + (i / 3 - 1) * f.strokeWidth, t, col(f.stroke, f.opacity * (c >> 24) / 255.f), q);
    }
    auto n0 = fontOf(st, f.font, f.bold);
    float z = fontPx(f) * s, g = f.letterSpacing;
    auto p = pos(x, y);
    float q = p.x;
    ImU32 k = c;
    int v0 = l->VtxBuffer.Size;
    if (dr) p.y -= n0->CalcTextSizeA(z, FLT_MAX, 0, "A").y / 2;
    auto out = [&](const char* a, const char* e) {
        if (a == e) return;
        float w = n0->CalcTextSizeA(z, FLT_MAX, 0, a, e).x;
        if (dr) l->AddText(n0, z, p, k, a, e);
        p.x += w;
    };
    auto a = v.c_str(), e = a + v.size(), n = a;
    while (n < e) {
        if (int j = colorTagSize(n, e)) {
            out(a, n);
            auto w = n[1] == 'a' ? d.th.accent : n[1] == 'm' ? d.th.muted : d.th.text;
            unsigned h = j == 9 ? strtoul(n + 2, 0, 16) : 0;
            k = n[1] == '/' ? c : (j == 9 ? IM_COL32(h >> 16, h >> 8 & 255, h & 255, 0) : col(w) & 0xFFFFFF) | (c & 0xFF000000);
            a = n += j;
            continue;
        }
        n++;
        while (n < e && (*n & 0xC0) == 0x80) n++;
        if (g) {
            out(a, n);
            p.x += g * s;
            a = n;
        }
    }
    out(a, e);
    if (dr && f.italic) italic(l, v0, pos(0, y).y);
    if (dr && f.rotation) rot(v0, {(q + p.x) / 2, pos(0, y).y}, f.rotation);
    if (dr && f.gradient && l->VtxBuffer.Size > v0) {
        float t = f.angle * 3.14159265f / 180, w = std::max(1.f, p.x - q) / 2;
        ImVec2 m((q + p.x) / 2, pos(0, y).y), u(cosf(t), sinf(t));
        float r = fabsf(u.x) * w + fabsf(u.y) * z / 2;
        for (int i = v0; i < l->VtxBuffer.Size; i++) {
            auto& b = l->VtxBuffer[i];
            float j = std::clamp(((b.pos.x - m.x) * u.x + (b.pos.y - m.y) * u.y) / r / 2 + .5f, 0.f, 1.f), x[4];
            for (int h = 0; h < 4; h++) x[h] = f.color[h] + (f.fill2[h] - f.color[h]) * j;
            b.col = col(x, f.opacity);
        }
    }
    return (p.x - q) / s;
}

float Draw::textWidth(const Element& f, const std::string& v) { return rawText(false, 0, 0, f, 0, v); }

float Draw::drawText(int p, float x, float y, const Element& a, const Element& b, float e, float h, const std::string& v, float al, float mw) {
    Element r = styled(p, a, b, e, h, 0);
    if (!r.visible) return 0;
    std::string q = v;
    if (r.uppercase)
        for (auto& c : q)
            if ((unsigned char)c < 128) c = (char)toupper(c);
    float w = textWidth(r, q);
    if (mw > 0 && w > mw) {
        while (!q.empty() && textWidth(r, q + "...") > mw) {
            q.pop_back();
            while (!q.empty() && (q.back() & 0xC0) == 0x80) q.pop_back();
        }
        q += "...";
        w = mw;
    }
    x += r.x - a.x - w * al, y += r.y - a.y;
    rawText(true, x, y, r, col(r.color, r.opacity), q);
    record(p, x, y - r.fontSize * .7f, w, r.fontSize * 1.4f);
    return w;
}

float Draw::drawText(int p, float x, float y, const Element& a, const std::string& v, float al, float mw) { return drawText(p, x, y, a, a, 0, 0, v, al, mw); }

void Draw::paragraph(const Element& f, const Element& t, const std::string& v) {
    float lh = f.fontSize * 1.4f, y = f.y + lh / 2;
    std::string c, w;
    auto put = [&] {
        drawText(pLabel, f.x + f.w * f.align / 2, y, t, c, f.align / 2.f);
        y += lh;
        c.clear();
    };
    for (char e : v + "\n") {
        if (e != ' ' && e != '\n') {
            w += e;
            continue;
        }
        if (f.wrap && !c.empty() && textWidth(t, c + " " + w) > f.w) put();
        c += (c.empty() ? "" : " ") + w;
        w.clear();
        if (e == '\n') put();
    }
}

void Draw::text(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    Element t = font(f.fontSize, f.bold, tc, a, f.letterSpacing);
    t.rotation = f.rotation, t.border = f.border, t.strokeWidth = f.strokeWidth;
    memcpy(t.stroke, f.stroke, 16);
    if (f.colorMode == 2 && th.accentGradient) t.gradient = 1, t.angle = th.accentAngle, memcpy(t.fill2, th.accent2, 16);
    if (f.gradient) t.gradient = 1, t.angle = f.angle, memcpy(t.fill2, f.fill2, 16);
    if (f.wrap || v.find('\n') != v.npos) paragraph(f, t, v);
    else drawText(pLabel, f.x + f.w * f.align / 2, y, t, t, on, hv, v, f.align / 2.f);
}
}
