#include "layout.h"

void credits(ui::El page) {
    ui::El remakeBox = page.addFrame("Remake box").at(7, 55.5f).size(275, 76).fill("#FFFFFF").radius(0);
    remakeBox.addText("Remake title").at(7.5f, -0.5f).size(246).text("Remake").fontSize(13);
    remakeBox.addText("Credit").at(7.5f, 24.5f).size(246).text("Remade by {#F4C2C2}@acegef{/} at {#F4C2C2}acegef{/}.win").fontSize(13);
    remakeBox.addText("Contact").at(7.5f, 46.5f).size(246).text("contact @ business@{#F4C2C2}acegef{/}.win").fontSize(13);

    ui::El toggleBox = page.addFrame("Toggle box").at(7, 137.5f).size(275, 92).fill("#FFFFFF").radius(0);
    toggleBox.addText("Toggle title").at(7.5f, -0.5f).size(246).text("Toggle").fontSize(13);
    toggleBox.addText("Toggle how").at(7.5f, 19.5f).size(246).text("Click to turn it on or off").fontSize(13);
    toggleBox.addText("Toggle code").at(7.5f, 37.5f).size(246).text("{m}addToggle / ui:Toggle").fontSize(13);
    toggleBox.addToggle("Toggle example").at(7.5f, 64).size(257).text("Example toggle").bind(CFG(ExampleToggle));

    ui::El sliderBox = page.addFrame("Slider box").at(7, 235.5f).size(275, 108).fill("#FFFFFF").radius(0);
    sliderBox.addText("Slider title").at(7.5f, -0.5f).size(246).text("Slider").fontSize(13);
    sliderBox.addText("Slider how").at(7.5f, 19.5f).size(246).text("Drag to change the number").fontSize(13);
    sliderBox.addText("Slider code").at(7.5f, 37.5f).size(246).text("{m}addSlider / ui:Slider").fontSize(13);
    sliderBox.addSlider("Slider example").at(7.5f, 62).size(257).text("Example slider").unit("/100").bind(CFG(ExampleSlider));

    ui::El buttonBox = page.addFrame("Button box").at(7, 349.5f).size(275, 98).fill("#FFFFFF").radius(0);
    buttonBox.addText("Button title").at(7.5f, -0.5f).size(246).text("Button").fontSize(13);
    buttonBox.addText("Button how").at(7.5f, 19.5f).size(246).text("Click to run your code").fontSize(13);
    buttonBox.addText("Button code").at(7.5f, 37.5f).size(246).text("{m}addButton / ui:Button").fontSize(13);
    buttonBox.addButton("Button example").at(7.5f, 65).size(257, 24).text("Example button").fill("#E3E3E8").event("ExampleButton").radius(12);

    ui::El textBoxBox = page.addFrame("Text box box").at(7, 453.5f).size(275, 108).fill("#FFFFFF").radius(0);
    textBoxBox.addText("Text box title").at(7.5f, -0.5f).size(246).text("Text box").fontSize(13);
    textBoxBox.addText("Text box how").at(7.5f, 19.5f).size(246).text("Click it, then type").fontSize(13);
    textBoxBox.addText("Text box code").at(7.5f, 37.5f).size(246).text("{m}addInput / ui:Input").fontSize(13);
    textBoxBox.addInput("Text box example").at(7.5f, 60).size(257).text("Example text").hint("Type here...").bind(CFG(ExampleText));

    ui::El dropdownBox = page.addFrame("Dropdown box").at(290.5f, 55.5f).size(265, 112).fill("#FFFFFF").radius(0);
    dropdownBox.addText("Dropdown title").at(9.5f, -0.5f).size(246).text("Dropdown").fontSize(13);
    dropdownBox.addText("Dropdown how").at(9.5f, 19.5f).size(246).text("Click to pick one option").fontSize(13);
    dropdownBox.addText("Dropdown code").at(9.5f, 37.5f).size(246).text("{m}addDropdown / ui:Dropdown").fontSize(13);
    dropdownBox.addDropdown("Dropdown example").at(9.5f, 60).size(243.5f).text("Example dropdown").part("label", ui::Look().y(1))
        .part("field", ui::Look().x(-10).w(223.5f)).part("arrow", ui::Look().x(4.5f)).options({"One", "Two", "Three"}).bind(CFG(ExampleDropdown));

    ui::El multiDropdownBox = page.addFrame("Multi dropdown box").at(290.5f, 173.5f).size(265, 112).fill("#FFFFFF").radius(0);
    multiDropdownBox.addText("Multi dropdown title").at(9.5f, -0.5f).size(246).text("Multi dropdown").fontSize(13);
    multiDropdownBox.addText("Multi dropdown how").at(9.5f, 19.5f).size(246).text("Click to pick several options").fontSize(13);
    multiDropdownBox.addText("Multi dropdown code").at(9.5f, 37.5f).size(246).text("{m}addDropdown / ui:Dropdown").fontSize(13);
    multiDropdownBox.addDropdown("Multi dropdown example").at(9.5f, 60).size(243.5f).text("Example multi dropdown").part("label", ui::Look().y(1))
        .part("field", ui::Look().x(-10).w(223.5f)).part("arrow", ui::Look().x(4.5f)).options({"One", "Two", "Three"}).bind(CFG(ExampleMultiDropdown));

    ui::El keybindBox = page.addFrame("Keybind box").at(290.5f, 291.5f).size(265, 92).fill("#FFFFFF").radius(0);
    keybindBox.addText("Keybind title").at(9.5f, -0.5f).size(246).text("Keybind").fontSize(13);
    keybindBox.addText("Keybind how").at(9.5f, 19.5f).size(246).text("Click it, then press a key").fontSize(13);
    keybindBox.addText("Keybind code").at(9.5f, 37.5f).size(246).text("{m}addKeybind / ui:Keybind").fontSize(13);
    keybindBox.addKeybind("Keybind example").at(9.5f, 64).size(243.5f).text("Example key").bind(CFG(ExampleKey));

    ui::El colorBox = page.addFrame("Color box").at(290.5f, 389.5f).size(265, 92).fill("#FFFFFF").radius(0);
    colorBox.addText("Color title").at(9.5f, -0.5f).size(246).text("Color").fontSize(13);
    colorBox.addText("Color how").at(9.5f, 19.5f).size(246).text("Click the square to pick a color").fontSize(13);
    colorBox.addText("Color code").at(9.5f, 37.5f).size(246).text("{m}addColor / ui:Color").fontSize(13);
    colorBox.addColor("Color example").at(9.5f, 64).size(243.5f).text("Example color").bind(CFG(ExampleColor));
}
