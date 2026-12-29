#include "layout.h"

void window(ui::El screen) {
    ui::El window = screen.addFrame("Window").at(671.5f, 117.5f).size(564.5f, 879).fill("#101010").strokePosition("outside").shadow(16)
        .shadowColor("#00000080").shadowY(5).radius(0).stroke("#00000060", 3);
    window.addFrame("Title bar").at(0, 0).size(564.5f, 26).fill("#0B0B0B").radius(0);
    window.addFrame("Title line").at(0, 26).size(564.5f, 1).fill("#333333").radius(0);
    window.addDragbar("Drag").at(0, 0).size(564.5f, 26);
    window.addIcon("Logo").at(8, 3.5f).size(14).icon("solar:ghost").fontSize(14).color("#F2F2F2").image("image0.png");
    window.addText("Title").at(27.5f, 2).size(200).text("Matcha - {#F4C2C2}acegef{#FFFFFF}.win").fontSize(13);

    ui::El pages = window.addTabs("Pages").at(-7.5f, 27.5f).size(440, 22).side("free").titleSize(13).gap(12.5f).labels("text").highlight("none")
        .itemPadding(0).edgeLine(false).part("itemLabel", ui::Look().color("#4B4B4B")).part("itemLabel:hover", ui::Look().color("#9A9A9A"))
        .part("itemLabel:on", ui::Look().color("#F2F2F2"));
    aiming(pages.addTab("Aiming"));
    credits(pages.addTab("Credits"));
}
