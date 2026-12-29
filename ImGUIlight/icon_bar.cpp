#include "layout.h"

void iconBar(ui::El screen) {
    ui::El iconBar = screen.addFrame("Icon bar").at(832.5f, 19.5f).size(252.5f, 44).fill("#FFFFFF").shadow(14).shadowColor("#00000040").shadowY(5)
        .radius(3);
    iconBar.addDragbar("Drag bar").at(0, 0).size(252.5f, 6);

    ui::El tools = iconBar.addTabs("Tools").at(8.5f, 5.5f).size(238, 34).side("free").gap(0).labels("icons").highlight("none").itemPadding(0).equal()
        .edgeLine(false).iconSize(19).part("itemIcon", ui::Look().color("#8A8A92")).part("itemIcon:hover", ui::Look().color("#55555C"))
        .part("itemIcon:on", ui::Look().color("#EE7CC8"));
    world(tools.addTab("World", "solar:earth"));
    player(tools.addTab("Player", "solar:walking"));
    scripts(tools.addTab("Scripts", "lucide:code"));
    lists(tools.addTab("Lists", "lucide:list-checks"));
    bots(tools.addTab("Bots", "solar:smile-circle"));
    themes(tools.addTab("Themes", "solar:palette-2"));
    chat(tools.addTab("Chat", "solar:dialog"));
}
