#pragma once
#include <windows.h>
#include <string>

struct Config {
    bool AimbotEnabled = true;
    int AimbotKey = VK_XBUTTON1;
    bool AimbotTeamCheck = false;
    bool AimbotHealthCheck = false;
    int AimbotHitPart = 1;
    int AimbotAimType = 0;
    float AimbotDistance = 5000;
    bool PredictionResolver = false;
    bool PredictionAimbotPrediction = false;
    float AimPredictionX = 4.98f;
    float AimPredictionY = 4.98f;
    bool PredictionSilentPrediction = false;
    float SilentPredictionX = 20;
    float SilentPredictionY = 20;
    bool AimbotFOVEnabled = false;
    float AimbotFOVColor[4] = {1, 1, 1, 1};
    float AimbotFOVFillColor[4] = {1, 1, 1, 0.3764706f};
    bool AimbotFOVFilled = false;
    float AimbotFOVSize = 342;
    int AimbotFOVStyle = 0;
    bool TriggerBotEnabled = false;
    int TriggerBotKey = 'Q';
    float TriggerBotThreshold = 40;
    float TriggerBotDelay = 1;
    bool SilentAimEnabled = false;
    int SilentAimKey = 'E';
    bool SilentAimHealthCheck = false;
    bool SilentAimKnockCheck = false;
    int SilentAimHitPart = 1;
    float SilentAimDistance = 5000;
    bool SilentFOVEnabled = false;
    float SilentFOVColor[4] = {1, 1, 1, 1};
    float SilentFOVFillColor[4] = {1, 1, 1, 0.3764706f};
    bool SilentFOVFilled = false;
    float SilentFOVSize = 165;
    int SilentFOVStyle = 0;
    bool SmoothnessEnabled = false;
    float SmoothnessX = 100;
    float SmoothnessY = 100;
    float Sensitivity = 2;
    bool MiscTeleportationMethod = false;
    int MiscType = 0;
    bool ExampleToggle = true;
    float ExampleSlider = 25;
    std::string ExampleText = "";
    int ExampleDropdown = 0;
    bool ExampleMultiDropdown[3] = {true, false, true};
    int ExampleKey = 'E';
    float ExampleColor[4] = {0.95686275f, 0.7607843f, 0.7607843f, 1};
};

inline Config config;
