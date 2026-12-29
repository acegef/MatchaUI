#include "layout.h"

static bool toggle = true;
static float slider = 50;
static int dropdown = 0;
static bool choices[3] = {true, false, true};

void newTab(ui::El page) {
    ui::El left = page.addSection("Left").at(7, 55.5f).size(275).side("free").text("Left side").fill("#141414").header("inside").radius(0).strokeWidth(2).noStroke();
    left.addToggle("NewTab Toggle").text("Toggle").bind("NewTabToggle", toggle);
    left.addSlider("NewTab Slider").text("Slider").max(200).bind("NewTabSlider", slider);
    left.addDropdown("NewTab Dropdown").text("Dropdown").options({"One", "Two", "Three"}).bind("NewTabDropdown", dropdown);

    ui::El right = page.addSection("Right").at(290.5f, 55.5f).size(265).side("free").text("Right side").fill("#141414").header("inside").radius(0).strokeWidth(2)
        .noStroke();
    right.addDropdown("NewTab Choices").text("Choose several").options({"One", "Two", "Three"}).bind("NewTabChoices", choices);
    right.addButton("NewTab Button").text("Button").fill("#FBBCEE").color("#101010");

    ui::on("NewTabToggle", [](const std::string& value) {
        ui::print("Toggle: %s", toggle ? "on" : "off");
    });

    ui::on("NewTabSlider", [](const std::string& value) {
        ui::print("Slider: %g", slider);
    });

    ui::on("NewTabDropdown", [](const std::string& value) {
        ui::print("Dropdown: %s", value.c_str());
    });

    ui::on("NewTabChoices", [](const std::string& value) {
        ui::print("Choices: %s", value.c_str());
    });

    ui::on("NewTab Button", [](const std::string& value) {
        ui::print("Button clicked");
    });
}
