#include "draw.h"

namespace ui {
void Draw::log(const Element& f) {
    auto& th = d.th;
    long long key = (long long)f.id << 32 | 0x7ffffffc;
    float z = f.fontSize, lh = z * 1.45f, y = f.y + 8;
    std::vector<std::pair<int, std::string>> v;
    if (!st.logClear[f.id]) {
        auto i = d.text.find(f.id);
        std::string c;
        if (i != d.text.end())
            for (char e : i->second + "\n")
                if (e == '\n') {
                    if (!c.empty()) v.push_back({c[0] == '!' ? 2 : c[0] == '?' ? 1 : 0, c.substr(c[0] == '!' || c[0] == '?')});
                    c.clear();
                } else c += e;
    }
    auto& g = st.logs[f.id];
    v.insert(v.end(), g.begin(), g.end());
    float m = v.size() * lh + 16 - f.h;
    if (st.lines[f.id] != (int)v.size()) st.lines[f.id] = (int)v.size(), st.scrollTo[key] = std::max(0.f, m);
    float sv = scroll(key, f.x, f.y, f.w, f.h, m);
    clip(f.x, f.y, f.w, f.h);
    const float er[4] = {.95f, .4f, .42f, 1}, wa[4] = {.95f, .75f, .35f, 1};
    for (auto& e : v) {
        float u = y - sv + lh / 2;
        y += lh;
        if (u < f.y - lh || u > f.y + f.h + lh) continue;
        drawText(e.first == 2 ? pError : e.first ? pWarning : pMessage, f.x + 10, u, font(z, 0, e.first == 2 ? er : e.first ? wa : th.muted, f.opacity), e.second, 0, f.w - 24);
    }
    unclip();
    if (m > 0) bar(key, f.x + f.w - 6, f.y, f.h, m, f.opacity);
}
}
