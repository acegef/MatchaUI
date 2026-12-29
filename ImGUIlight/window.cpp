#include "layout.h"

void window(ui::El screen) {
    ui::El window = screen.addFrame("Window").at(671.5f, 117.5f).size(564.5f, 879).fill("#F4F4F6").strokePosition("outside").shadow(16)
        .shadowColor("#00000050").shadowY(5).radius(0).stroke("#00000030", 3);
    window.addFrame("Title bar").at(0, 0).size(564.5f, 26).fill("#FFFFFF").radius(0);
    window.addFrame("Title line").at(0, 26).size(564.5f, 1).fill("#DADADF").radius(0);
    window.addDragbar("Drag").at(0, 0).size(564.5f, 26);
    window.addIcon("Logo").at(8, 3.5f).size(14).icon("solar:ghost").fontSize(14).tint("#000000").color("#26262A").image("image0.png");
    window.addText("Title").at(27.5f, 2).size(200).text("Matcha - {#F4C2C2}acegef{/}.win").fontSize(13);

    ui::El pages = window.addTabs("Pages").at(-7.5f, 27.5f).size(440, 22).side("free").titleSize(13).gap(12.5f).labels("text").highlight("none")
        .itemPadding(0).edgeLine(false).part("itemLabel", ui::Look().color("#8A8A92")).part("itemLabel:hover", ui::Look().color("#55555C"))
        .part("itemLabel:on", ui::Look().color("#1A1A1E"));
    aiming(pages.addTab("Aiming"));
    credits(pages.addTab("Credits"));
}
