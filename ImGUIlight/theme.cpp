#include "layout.h"

void theme() {
    auto& t = ui::theme();
    ui::hex(t.accent, "#F49AD8");
    ui::hex(t.text, "#26262A");
    ui::hex(t.muted, "#8A8A92");
    ui::hex(t.control, "#EDEDF0");
    ui::hex(t.line, "#FFFFFF00");
    ui::hex(t.knob, "#FFFFFF");
    ui::hex(t.sliderKnob, "#FFFFFF");
    ui::hex(t.onAccent, "#26262A");
    t.gradient = 0;
    t.radius = 3;
    t.rowHeight = 20;
    t.textSize = 13;
    t.switchWidth = 28;
    t.switchHeight = 15;
    t.switchRadius = 8;
    t.valueBadge = false;
    t.lowerKeys = true;
    t.accentGradient = false;
    ui::hex(t.accent2, "#8C5CF2");
    t.accentAngle = 0;
    t.speed = 16;
    t.menuKey = VK_INSERT;

    ui::style("toggle", "checkbox");
    ui::style("slider", "bar");
    ui::style("dropdown", "box");
    ui::style("font", "Segoe UI");
    t.font = ui::font("Proggy-Clean-400.ttf");
    t.boldFont = ui::font("Proggy-Clean-400.ttf");

    ui::part("toggle.field", ui::Look().y(-1).w(18).h(18).fill("#E3E3E8").radius(9).stroke("#00000000", 0));
    ui::part("toggle.field:on", ui::Look().fill("#F49AD8"));
    ui::part("toggle.check", ui::Look().visible(false));
    ui::part("toggle.label", ui::Look().x(-3));
    ui::part("toggle.key", ui::Look().w(60).h(18).fill("#EDEDF0").radius(3).strokeWidth(0).border(false));
    ui::part("toggle.value", ui::Look().fontSize(13));
    ui::part("toggle.swatch", ui::Look().x(2).y(-2).w(18).h(18).radius(3).stroke("#00000038"));
    ui::part("slider.track", ui::Look().fill("#E3E3E8"));
    ui::part("slider.value", ui::Look().color("#26262A").fontSize(13).strokeWidth(0).border(false));
    ui::part("dropdown.field", ui::Look().y(-2).h(22).fill("#E3E3E8").radius(11).strokeWidth(0).border(false));
    ui::part("dropdown.value", ui::Look().fontSize(13));
    ui::part("dropdown.arrow", ui::Look().color("#26262A").icon("solar:alt-arrow-down").fontSize(15));
    ui::part("color.swatch", ui::Look().x(2).y(-2).w(18).h(18).radius(3).stroke("#00000038"));
    ui::part("slider.knob", ui::Look().stroke("#00000038"));
}
