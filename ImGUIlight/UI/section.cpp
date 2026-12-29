#include "draw.h"

namespace ui {
void Draw::section(const Element& f, const Info& wi) {
    auto& th = d.th;
    auto [ac, tc, a, y, hv, on, pr, v] = wi;
    float p = f.header ? f.padding : 0, z = f.titleSize ? f.titleSize : f.header ? th.textSize : th.textSize + .5f;
    if (f.topLine > 0) drawBox(pTopLine, shape(f.x, f.y + (f.header ? 0 : headerHeight(f)), f.w, f.topLine, ac, a, 0));
    if (f.header == 2) return;
    y = f.y + (f.header ? f.padding + z / 2 : 16);
    const float* c = f.colorMode ? tc : f.header ? th.text : th.muted;
    drawIcon(pIcon, f.icon, f.x + 2 + p, y, 15, f.header ? ac : th.muted, a);
    float x = f.x + (f.icon ? 27 : f.header ? 0 : 2) + p, w = drawText(pTitle, x, y, font(z, f.header && !f.bold, c, a, f.letterSpacing), v);
    if (f.titleLine && f.linePosition) drawLine(pLine, x + w + f.lineLeft, y, f.x + f.w - f.lineRight - x - w - f.lineLeft, f.lineThickness, th.line, a);
    else if (f.titleLine) underline(f, f.x, f.w, y + z / 2 + f.lineGap, th.line, a);
}
}
