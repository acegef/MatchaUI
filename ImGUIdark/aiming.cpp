#include "layout.h"

void aiming(ui::El page) {
    ui::El aimbot = page.addFrame("Aimbot").at(7, 55.5f).size(275, 220.5f).fill("#141414").radius(0);
    aimbot.addText("Aimbot title").at(7.5f, -0.5f).size(200).text("Aimbot").fontSize(13);
    aimbot.addToggle("Aimbot Enabled").at(7.5f, 24.5f).size(259.5f).text("Enabled").bind(CFG(AimbotEnabled)).key(CFG(AimbotKey));
    aimbot.addToggle("Aimbot Team Check").at(7.5f, 48.5f).size(259.5f).text("Team Check").bind(CFG(AimbotTeamCheck));
    aimbot.addToggle("Aimbot Health Check (?)").at(7.5f, 72).size(259.5f).text("Health Check (?)").bind(CFG(AimbotHealthCheck));
    aimbot.addDropdown("Aimbot Hit Part").at(7.5f, 87.5f).size(257).text("Hit Part").part("label", ui::Look().y(1))
        .part("field", ui::Look().x(-10).w(237)).part("arrow", ui::Look().x(3.5f)).options({"Head", "Body", "Closest"}).bind(CFG(AimbotHitPart));
    aimbot.addDropdown("Aimbot Aim Type").at(7.5f, 128).size(257).text("Aim Type").part("label", ui::Look().y(2.5f))
        .part("field", ui::Look().x(-10).w(237)).part("arrow", ui::Look().x(3.5f)).options({"Mouse", "Camera"}).bind(CFG(AimbotAimType));
    aimbot.addSlider("Aimbot Distance").at(7.5f, 171).size(257).text("Distance").max(5000).unit("/5000").part("label", ui::Look().y(0.5f))
        .bind(CFG(AimbotDistance));

    ui::El prediction = page.addFrame("Prediction").at(7, 282.5f).size(275, 252.5f).fill("#141414").radius(0);
    prediction.addText("Prediction title").at(7.5f, 0.5f).size(200).text("Prediction").fontSize(13);
    prediction.addToggle("Prediction Resolver").at(7.5f, 24.5f).size(259.5f).text("Resolver").bind(CFG(PredictionResolver));
    prediction.addToggle("Prediction Aimbot Prediction (?").at(7.5f, 48).size(259.5f).text("Aimbot Prediction (?)")
        .bind(CFG(PredictionAimbotPrediction));
    prediction.addSlider("Aim Prediction X").at(7.5f, 65).size(257).max(20).decimals(2).unit("/20.00").part("label", ui::Look().y(0))
        .bind(CFG(AimPredictionX));
    prediction.addSlider("Aim Prediction Y").at(7.5f, 103).size(257).max(20).decimals(2).unit("/20.00").part("label", ui::Look().y(0.5f))
        .bind(CFG(AimPredictionY));
    prediction.addToggle("Prediction Silent Prediction (?").at(7.5f, 148.5f).size(259.5f).text("Silent Prediction (?)")
        .bind(CFG(PredictionSilentPrediction));
    prediction.addSlider("Silent Prediction X").at(7.5f, 164).size(257).max(20).decimals(2).unit("/20.00").part("label", ui::Look().y(0))
        .bind(CFG(SilentPredictionX));
    prediction.addSlider("Silent Prediction Y").at(7.5f, 202).size(257).max(20).decimals(2).unit("/20.00").part("label", ui::Look().y(0.5f))
        .bind(CFG(SilentPredictionY));

    ui::El aimbotFOV = page.addFrame("Aimbot FOV").at(7, 541).size(275, 156.5f).fill("#141414").radius(0);
    aimbotFOV.addText("Aimbot FOV title").at(7.5f, 1).size(200).text("Aimbot FOV").fontSize(13);
    aimbotFOV.addToggle("Aimbot FOV Enabled").at(7.5f, 26.5f).size(236.5f).text("Enabled").bind(CFG(AimbotFOVEnabled)).swatch(CFG(AimbotFOVColor));
    aimbotFOV.addColor("Aimbot FOV fill color").at(246, 26.5f).size(22).text("").bind(CFG(AimbotFOVFillColor));
    aimbotFOV.addToggle("Aimbot FOV Filled").at(7.5f, 49.5f).size(259.5f).text("Filled").bind(CFG(AimbotFOVFilled));
    aimbotFOV.addSlider("Aimbot FOV Size").at(7.5f, 66.5f).size(257).text("Size").max(500).unit("/500").part("label", ui::Look().y(0))
        .bind(CFG(AimbotFOVSize));
    aimbotFOV.addDropdown("Aimbot FOV Style").at(7.5f, 102.5f).size(257).text("Style").part("label", ui::Look().y(2.5f))
        .part("field", ui::Look().x(-10).w(237)).part("arrow", ui::Look().x(3.5f)).options({"Smooth", "Static", "Rainbow"}).bind(CFG(AimbotFOVStyle));

    ui::El triggerBot = page.addFrame("Trigger Bot").at(7, 704).size(275, 141).fill("#141414").radius(0);
    triggerBot.addText("Trigger Bot title").at(7.5f, 2).size(200).text("Trigger Bot").fontSize(13);
    triggerBot.addToggle("Trigger Bot Enabled").at(7.5f, 28).size(259.5f).text("Enabled").bind(CFG(TriggerBotEnabled)).key(CFG(TriggerBotKey));
    triggerBot.addSlider("Trigger Bot Threshold").at(7.5f, 45).size(257).text("Threshold").unit("/100").part("label", ui::Look().y(1))
        .bind(CFG(TriggerBotThreshold));
    triggerBot.addSlider("Trigger Bot Delay (ms)").at(7.5f, 83.5f).size(257).text("Delay (ms)").min(1).max(2000).unit("/2000")
        .part("label", ui::Look().y(0.5f)).bind(CFG(TriggerBotDelay));

    ui::El silentAim = page.addFrame("Silent Aim").at(290.5f, 55.5f).size(265, 179).fill("#141414").radius(0);
    silentAim.addText("Silent Aim title").at(9.5f, -1.5f).size(200).text("Silent Aim").fontSize(13);
    silentAim.addToggle("Silent Aim Enabled").at(9.5f, 24).size(246).text("Enabled").bind(CFG(SilentAimEnabled)).key(CFG(SilentAimKey));
    silentAim.addToggle("Silent Aim Health Check").at(9.5f, 48).size(246).text("Health Check").bind(CFG(SilentAimHealthCheck));
    silentAim.addToggle("Silent Aim Knock Check (?)").at(9.5f, 71).size(246).text("Knock Check (?)").bind(CFG(SilentAimKnockCheck));
    silentAim.addDropdown("Silent Aim Hit Part").at(9.5f, 86.5f).size(243.5f).text("Hit Part").part("label", ui::Look().y(2))
        .part("field", ui::Look().x(-10).w(223.5f)).part("arrow", ui::Look().x(4.5f)).options({"Head", "Body", "Closest"}).bind(CFG(SilentAimHitPart));
    silentAim.addSlider("Silent Aim Distance").at(9.5f, 128.5f).size(243.5f).text("Distance").max(5000).unit("/5000")
        .part("label", ui::Look().y(0.5f)).bind(CFG(SilentAimDistance));

    ui::El silentFOV = page.addFrame("Silent FOV").at(290.5f, 240.5f).size(265, 159).fill("#141414").radius(0);
    silentFOV.addText("Silent FOV title").at(9.5f, 1.5f).size(200).text("Silent FOV").fontSize(13);
    silentFOV.addToggle("Silent FOV Enabled").at(9.5f, 27).size(226).text("Enabled").bind(CFG(SilentFOVEnabled)).swatch(CFG(SilentFOVColor));
    silentFOV.addColor("Silent FOV fill color").at(237.5f, 27).size(22).text("").bind(CFG(SilentFOVFillColor));
    silentFOV.addToggle("Silent FOV Filled").at(9.5f, 50).size(246).text("Filled").bind(CFG(SilentFOVFilled));
    silentFOV.addSlider("Silent FOV Size").at(9.5f, 67).size(243.5f).text("Size").max(500).unit("/500").part("label", ui::Look().y(0.5f))
        .bind(CFG(SilentFOVSize));
    silentFOV.addDropdown("Silent FOV Style").at(9.5f, 103.5f).size(243.5f).text("Style").part("label", ui::Look().y(2))
        .part("field", ui::Look().x(-10).w(223.5f)).part("arrow", ui::Look().x(4.5f)).options({"Smooth", "Static", "Rainbow"})
        .bind(CFG(SilentFOVStyle));

    ui::El smoothness = page.addFrame("Smoothness").at(290.5f, 406).size(265, 173).fill("#141414").radius(0);
    smoothness.addText("Smoothness title").at(9.5f, 0.5f).size(200).text("Smoothness").fontSize(13);
    smoothness.addToggle("Smoothness Enabled").at(9.5f, 25).size(246).text("Enabled").bind(CFG(SmoothnessEnabled));
    smoothness.addSlider("Smoothness X").at(9.5f, 42.5f).size(243.5f).decimals(2).unit("/100.00").part("label", ui::Look().y(0))
        .bind(CFG(SmoothnessX));
    smoothness.addSlider("Smoothness Y").at(9.5f, 81).size(243.5f).decimals(2).unit("/100.00").part("label", ui::Look().y(-0.5f))
        .bind(CFG(SmoothnessY));
    smoothness.addSlider("Sensitivity").at(9.5f, 118.5f).size(243.5f).max(2).decimals(2).unit("/2.00").part("label", ui::Look().y(0.5f))
        .bind(CFG(Sensitivity));

    ui::El miscellaneous = page.addFrame("Miscellaneous").at(290.5f, 585.5f).size(265, 97.5f).fill("#141414").radius(0);
    miscellaneous.addText("Miscellaneous title").at(9.5f, 0.5f).size(200).text("Miscellaneous").fontSize(13);
    miscellaneous.addToggle("Misc Teleportation Method (?)").at(9.5f, 26).size(246).text("Teleportation Method (?)")
        .bind(CFG(MiscTeleportationMethod));
    miscellaneous.addDropdown("Misc Type").at(9.5f, 41).size(243.5f).text("Type").part("label", ui::Look().y(2))
        .part("field", ui::Look().x(-10).w(223.5f)).part("arrow", ui::Look().x(4.5f)).options({"Camera", "Mouse", "Character"}).bind(CFG(MiscType));
}
