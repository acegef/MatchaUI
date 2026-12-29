#include "layout.h"

static void windowEvents() {
    ui::on("Pages", [](const std::string& value) {
        ui::print("Pages: %s", value.c_str());
    });
}

static void aimingEvents() {
    ui::on("AimbotEnabled", [](const std::string& value) {
        ui::print("Aimbot Enabled: %s", config.AimbotEnabled ? "on" : "off");
    });

    ui::on("AimbotKey", [](const std::string& value) {
        ui::print("Aimbot Enabled key: %s", ui::keyName(config.AimbotKey).c_str());
    });

    ui::on("AimbotTeamCheck", [](const std::string& value) {
        ui::print("Aimbot Team Check: %s", config.AimbotTeamCheck ? "on" : "off");
    });

    ui::on("AimbotHealthCheck", [](const std::string& value) {
        ui::print("Aimbot Health Check: %s", config.AimbotHealthCheck ? "on" : "off");
    });

    ui::on("AimbotHitPart", [](const std::string& value) {
        ui::print("Aimbot Hit Part: %s", value.c_str());
    });

    ui::on("AimbotAimType", [](const std::string& value) {
        ui::print("Aimbot Aim Type: %s", value.c_str());
    });

    ui::on("AimbotDistance", [](const std::string& value) {
        ui::print("Aimbot Distance: %g", config.AimbotDistance);
    });

    ui::on("PredictionResolver", [](const std::string& value) {
        ui::print("Prediction Resolver: %s", config.PredictionResolver ? "on" : "off");
    });

    ui::on("PredictionAimbotPrediction", [](const std::string& value) {
        ui::print("Prediction Aimbot Prediction: %s", config.PredictionAimbotPrediction ? "on" : "off");
    });

    ui::on("AimPredictionX", [](const std::string& value) {
        ui::print("Aim Prediction X: %g", config.AimPredictionX);
    });

    ui::on("AimPredictionY", [](const std::string& value) {
        ui::print("Aim Prediction Y: %g", config.AimPredictionY);
    });

    ui::on("PredictionSilentPrediction", [](const std::string& value) {
        ui::print("Prediction Silent Prediction: %s", config.PredictionSilentPrediction ? "on" : "off");
    });

    ui::on("SilentPredictionX", [](const std::string& value) {
        ui::print("Silent Prediction X: %g", config.SilentPredictionX);
    });

    ui::on("SilentPredictionY", [](const std::string& value) {
        ui::print("Silent Prediction Y: %g", config.SilentPredictionY);
    });

    ui::on("AimbotFOVEnabled", [](const std::string& value) {
        ui::print("Aimbot FOV Enabled: %s", config.AimbotFOVEnabled ? "on" : "off");
    });

    ui::on("AimbotFOVColor", [](const std::string& value) {
        ui::print("Aimbot FOV Enabled color: %s", value.c_str());
    });

    ui::on("AimbotFOVFillColor", [](const std::string& value) {
        ui::print("Aimbot FOV fill color: %s", value.c_str());
    });

    ui::on("AimbotFOVFilled", [](const std::string& value) {
        ui::print("Aimbot FOV Filled: %s", config.AimbotFOVFilled ? "on" : "off");
    });

    ui::on("AimbotFOVSize", [](const std::string& value) {
        ui::print("Aimbot FOV Size: %g", config.AimbotFOVSize);
    });

    ui::on("AimbotFOVStyle", [](const std::string& value) {
        ui::print("Aimbot FOV Style: %s", value.c_str());
    });

    ui::on("TriggerBotEnabled", [](const std::string& value) {
        ui::print("Trigger Bot Enabled: %s", config.TriggerBotEnabled ? "on" : "off");
    });

    ui::on("TriggerBotKey", [](const std::string& value) {
        ui::print("Trigger Bot Enabled key: %s", ui::keyName(config.TriggerBotKey).c_str());
    });

    ui::on("TriggerBotThreshold", [](const std::string& value) {
        ui::print("Trigger Bot Threshold: %g", config.TriggerBotThreshold);
    });

    ui::on("TriggerBotDelay", [](const std::string& value) {
        ui::print("Trigger Bot Delay (ms): %g", config.TriggerBotDelay);
    });

    ui::on("SilentAimEnabled", [](const std::string& value) {
        ui::print("Silent Aim Enabled: %s", config.SilentAimEnabled ? "on" : "off");
    });

    ui::on("SilentAimKey", [](const std::string& value) {
        ui::print("Silent Aim Enabled key: %s", ui::keyName(config.SilentAimKey).c_str());
    });

    ui::on("SilentAimHealthCheck", [](const std::string& value) {
        ui::print("Silent Aim Health Check: %s", config.SilentAimHealthCheck ? "on" : "off");
    });

    ui::on("SilentAimKnockCheck", [](const std::string& value) {
        ui::print("Silent Aim Knock Check: %s", config.SilentAimKnockCheck ? "on" : "off");
    });

    ui::on("SilentAimHitPart", [](const std::string& value) {
        ui::print("Silent Aim Hit Part: %s", value.c_str());
    });

    ui::on("SilentAimDistance", [](const std::string& value) {
        ui::print("Silent Aim Distance: %g", config.SilentAimDistance);
    });

    ui::on("SilentFOVEnabled", [](const std::string& value) {
        ui::print("Silent FOV Enabled: %s", config.SilentFOVEnabled ? "on" : "off");
    });

    ui::on("SilentFOVColor", [](const std::string& value) {
        ui::print("Silent FOV Enabled color: %s", value.c_str());
    });

    ui::on("SilentFOVFillColor", [](const std::string& value) {
        ui::print("Silent FOV fill color: %s", value.c_str());
    });

    ui::on("SilentFOVFilled", [](const std::string& value) {
        ui::print("Silent FOV Filled: %s", config.SilentFOVFilled ? "on" : "off");
    });

    ui::on("SilentFOVSize", [](const std::string& value) {
        ui::print("Silent FOV Size: %g", config.SilentFOVSize);
    });

    ui::on("SilentFOVStyle", [](const std::string& value) {
        ui::print("Silent FOV Style: %s", value.c_str());
    });

    ui::on("SmoothnessEnabled", [](const std::string& value) {
        ui::print("Smoothness Enabled: %s", config.SmoothnessEnabled ? "on" : "off");
    });

    ui::on("SmoothnessX", [](const std::string& value) {
        ui::print("Smoothness X: %g", config.SmoothnessX);
    });

    ui::on("SmoothnessY", [](const std::string& value) {
        ui::print("Smoothness Y: %g", config.SmoothnessY);
    });

    ui::on("Sensitivity", [](const std::string& value) {
        ui::print("Sensitivity: %g", config.Sensitivity);
    });

    ui::on("MiscTeleportationMethod", [](const std::string& value) {
        ui::print("Misc Teleportation Method: %s", config.MiscTeleportationMethod ? "on" : "off");
    });

    ui::on("MiscType", [](const std::string& value) {
        ui::print("Misc Type: %s", value.c_str());
    });
}

static void creditsEvents() {
    ui::on("ExampleToggle", [](const std::string& value) {
        ui::print("Toggle example: %s", config.ExampleToggle ? "on" : "off");
    });

    ui::on("ExampleSlider", [](const std::string& value) {
        ui::print("Slider example: %g", config.ExampleSlider);
    });

    ui::on("ExampleButton", [](const std::string& value) {
        ui::print("Button example clicked");
    });

    ui::on("ExampleText", [](const std::string& value) {
        ui::print("Text box example: %s", value.c_str());
    });

    ui::on("ExampleDropdown", [](const std::string& value) {
        ui::print("Dropdown example: %s", value.c_str());
    });

    ui::on("ExampleMultiDropdown", [](const std::string& value) {
        ui::print("Multi dropdown example: %s", value.c_str());
    });

    ui::on("ExampleKey", [](const std::string& value) {
        ui::print("Keybind example: %s", ui::keyName(config.ExampleKey).c_str());
    });

    ui::on("ExampleColor", [](const std::string& value) {
        ui::print("Color example: %s", value.c_str());
    });
}

static void iconBarEvents() {
    ui::on("Tools", [](const std::string& value) {
        ui::print("Tools: %s", value.c_str());
    });
}

void events() {
    ui::openConsole();
    windowEvents();
    aimingEvents();
    creditsEvents();
    iconBarEvents();
}
