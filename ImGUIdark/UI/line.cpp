#include "draw.h"

namespace ui {
void Draw::drawLine(int p, float x, float y, float w, float h, const float* c, float a) {
    Element f = shape(x, y, w, h, c, a);
    f = styled(p, f, f);
    record(p, f.x, f.y - 2, f.w, f.h + 4);
    if (!f.visible) return;
    if (f.gradient || f.shine > 0) return box(l, f, st.assets, o, s);
    auto q = pos(f.x, f.y);
    q = {roundf(q.x), roundf(q.y)};
    w = f.w, h = f.h;
    l->AddRectFilled(q, {q.x + (h > w ? std::max(1.f, roundf(w * s)) : w * s), q.y + (h > w ? h * s : std::max(1.f, roundf(h * s)))}, col(f.fill, f.opacity));
}

void Draw::underline(const Element& f, float x, float w, float y, const float* c, float a) {
    float m = std::max(1.f, w - f.lineLeft - f.lineRight), n = f.lineLength > 0 ? std::min(f.lineLength, m) : m;
    drawLine(pLine, x + f.lineLeft + (m - n) * f.lineAlign / 2, y, n, f.lineThickness, c, a);
}

void Draw::line(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    f.h > f.w ? drawLine(pLine, f.x + f.w / 2, f.y, f.strokeWidth == 2 ? 1 : f.strokeWidth, f.h, f.colorMode ? tc : th.line, a * (f.colorMode ? 1 : 1.4f)) : drawLine(pLine, f.x, y, f.w, f.strokeWidth == 2 ? 1 : f.strokeWidth, f.colorMode ? tc : th.line, a * (f.colorMode ? 1 : 1.4f));
}
}
