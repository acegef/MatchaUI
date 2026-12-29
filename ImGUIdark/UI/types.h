#pragma once
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "imgui.h"

namespace ui {
using Microsoft::WRL::ComPtr;

enum { kFrame, kText, kIcon, kLine, kSection, kSidebar, kTabs, kButton, kToggle, kSlider, kRange, kDropdown, kInput, kKeybind, kColor, kDragbar, kKeybinds, kToast, kFiles, kCode, kLog, kSplitter, kCount };

enum { pBox, pTrack, pKnob, pDot, pFill, pLabel, pValue, pBadge, pRow, pField, pCheck, pKey, pSwatch, pGear, pArrow, pIcon, pTitle, pMessage, pLine, pTopLine, pCategory, pItem, pItemLabel, pItemIcon, pIndicator, pLogo, pEdge, pSearch, pScrollbar, pPopup, pOption, pSelected, pEmpty, pFileIcon, pFile, pClose, pAdd, pNumber, pCurrentLine, pKeyword, pString, pComment, pFunction, pDigit, pSymbol, pWarning, pError, pCount };

struct Element {
    char name[32] = "Frame";
    float x = 0, y = 0, w = 400, h = 260;
    int rounded = 1, linked = 1;
    float radius[4] = {16, 16, 16, 16};
    float squircle = 0;
    float fill[4] = {.13f, .14f, .18f, 1};
    int gradient = 0;
    float fill2[4] = {.42f, .36f, .95f, 1};
    float angle = 90;
    int image = -1, imageFit = 0;
    float imageOpacity = 1, imageBlur = 0;
    int border = 0, strokePosition = 0;
    float strokeWidth = 2;
    float stroke[4] = {1, 1, 1, .25f};
    float opacity = 1, blur = 0;
    int glass = 0;
    float glassBlur = 24, glassTint = .35f, glassGrain = .35f, glassSaturation = 1.3f;
    int visible = 1, lock = 0;
    int id = 0, parent = 0, kind = 0, tabs = 0, tab = 0, side = 0;
    int bind = 0, keyBind = 0, swatchBind = 0, textBind = 0, icon = 0;
    int align = 0, bold = 0, colorMode = 0, decimals = 0, oneLine = 0, hasKey = 0, hasSwatch = 0, header = 0, search = 0;
    float fontSize = 15, min = 0, max = 100, shadow = 0;
    float color[4] = {.29f, .48f, .75f, 1};
    float shadowColor[4] = {0, 0, 0, .6f};
    char text[64] = "", hint[32] = "", unit[8] = "";
    float gradientX = .5f, gradientY = .5f, gradientSize = .6f;
    float pagePadding[4] = {14, 12, 14, 12};
    float columnGap = 12, padding = 12, gap = 4, topLine = 0, titleSize = 0, letterSpacing = 0;
    float itemSize = 0, itemPadding = 9, inset = 0, itemRadius = 5, start = 0, duration = 4;
    int look = 0, highlight = 0, labels = 0, equal = 0, edgeLine = 1, titleLine = 0, uppercase = 0;
    int gear = 0, opens = 0, popup = 0, alwaysShow = 0;
    int font = -1, dock = 0, wrap = 0, hand = 0, accentFill = 0, action = 0, actionTab = 0, actionToggle = 0, enabledWhen = 0, visibleWhen = 0;
    float rotation = 0, iconRotation = 0, iconSize = 0, dockMargin = 0;
    float shine = 0, shineGlow = 0, shineX = 1, shineY = 0, shineSize = .6f;
    float shineColor[4] = {1, 1, 1, 1};
    float tint[4] = {1, 1, 1, 0};
    char event[32] = "", tooltip[64] = "";
    int italic = 0, open = 0, backdrop = 0;
    float lineGap = 10, lineSpace = 12, lineLeft = 8, lineRight = 8, lineLength = 0, lineThickness = 1;
    int lineAlign = 0, linePosition = 0;
    float shadowX = 0, shadowY = 6;
};

struct Field {
    size_t o;
    int c, t;
};

#define X(m, c, t) {offsetof(Element, m), c, t}

inline const Field fields[] = {X(x, 1, 0), X(y, 1, 0), X(w, 1, 0), X(h, 1, 0), X(radius, 4, 0), X(fill, 4, 0), X(gradient, 1, 1), X(fill2, 4, 0), X(angle, 1, 0), X(gradientX, 1, 0), X(gradientY, 1, 0), X(gradientSize, 1, 0), X(border, 1, 1), X(stroke, 4, 0), X(strokeWidth, 1, 0), X(strokePosition, 1, 1), X(opacity, 1, 0), X(shadow, 1, 0), X(shadowColor, 4, 0), X(blur, 1, 0), X(squircle, 1, 0), X(image, 1, 1), X(imageFit, 1, 1), X(imageOpacity, 1, 0), X(imageBlur, 1, 0), X(glass, 1, 1), X(glassBlur, 1, 0), X(glassTint, 1, 0), X(glassGrain, 1, 0), X(glassSaturation, 1, 0), X(color, 4, 0), X(fontSize, 1, 0), X(bold, 1, 1), X(font, 1, 1), X(letterSpacing, 1, 0), X(uppercase, 1, 1), X(rotation, 1, 0), X(icon, 1, 1), X(visible, 1, 1), X(shine, 1, 0), X(shineGlow, 1, 0), X(shineX, 1, 0), X(shineY, 1, 0), X(shineSize, 1, 0), X(shineColor, 4, 0), X(tint, 4, 0), X(linked, 1, 1), X(italic, 1, 1), X(shadowX, 1, 0), X(shadowY, 1, 0)};

#undef X

inline const int pfr = 4, pfg = 6, pfs = 12, pfn = sizeof fields / sizeof *fields;

struct Part {
    int ow = 0, kind = -1, p = 0, s = 0, it = 0, z = 0;
    unsigned long long m = 0;
    Element f;
};

struct Item {
    int id = 0, ow = 0, icon = 0;
    char name[32] = "", category[32] = "", folder[128] = "";
};

struct Setting {
    int id = 0, t = 0, ow = 0, sl = 0;
    float v[4] = {};
    char name[32] = "", s[128] = "";
};

struct Theme {
    float accent[4] = {.29f, .48f, .75f, 1};
    float text[4] = {.92f, .93f, .94f, 1};
    float muted[4] = {.53f, .54f, .55f, 1};
    float control[4] = {.12f, .125f, .13f, 1};
    float line[4] = {1, 1, 1, .07f};
    int font = -1, boldFont = -1, menuKey = 0;
    float knob[4] = {1, 1, 1, 1};
    float sliderKnob[4] = {1, 1, 1, 1};
    float onAccent[4] = {1, 1, 1, 1};
    float gradient = .16f, radius = 5, rowHeight = 30, textSize = 13.5f, switchWidth = 28, switchHeight = 15, switchRadius = 8;
    int toggle = 1, slider = 1, dropdown = 1, valueBadge = 1, systemFont = 0, lowerKeys = 0;
    float accent2[4] = {.55f, .36f, .95f, 1};
    float accentAngle = 0, speed = 16;
    int accentGradient = 0, iconFont = -1;
};

struct Doc {
    std::vector<Element> elements;
    std::vector<Item> items;
    std::vector<Setting> settings;
    std::vector<Part> parts;
    std::map<int, std::string> text;
    Theme th;
    float bg[4] = {.06f, .065f, .08f, 1};
};

struct Asset {
    std::vector<unsigned char> b;
    std::string name;
    float scale = 1;
    ComPtr<ID3D11ShaderResourceView> v;
    int w = 0, h = 0;
};

struct Hit {
    int n, i;
    float x, y, w, h;
};

struct Region {
    float x, y, w, h, m;
    const Element* f;
};

struct PartBox {
    int id, it, p;
    float x, y, w, h;
};

struct Event {
    std::string n, v;
    int id;
};

struct Listing {
    unsigned long long t = 0;
    std::vector<std::string> v;
};

struct Complete {
    std::vector<std::string> w;
    std::string p;
    int i = 0, n = -1, c = 0, t = 0;
    ImVec2 a, b;
};

struct State {
    std::map<int, Complete> complete;
    std::vector<std::string> words;
    std::vector<Asset> assets;
    std::vector<ImFont*> fonts;
    std::vector<PartBox> boxes;
    std::vector<Event> events;
    std::map<int, std::array<Element, 2>> pressed2;
    std::map<int, float> hover, active, press;
    std::map<int, std::vector<std::pair<int, std::string>>> logs;
    std::map<int, bool> logClear, folded;
    std::map<int, int> lines, cursor, caret;
    std::map<std::string, bool> folders;
    std::map<int, std::string> search;
    std::map<int, Listing> listing;
    std::map<int, std::array<ImFont*, 2>> codeFont;
    std::map<int, int> codeSize;
    std::map<ImFont*, float> fontScale;
    int pi = 0, pp = -1, ps = 0, windowAction = 0, splitId = 0;
    ImVec2 splitMove;
    std::map<int, int> openTab;
    std::map<int, float> anims;
    std::map<int, ImVec2> offset;
    std::map<int, std::array<float, 4>> local;
    std::map<int, std::array<char, 128>> typed;
    std::map<int, bool> keyDown, popups;
    std::map<int, double> toasts;
    std::map<long long, float> scrollTo, scrollNow;
    std::map<long long, Region> regions;
    std::string toastTitle, toastText;
    ImVec2 wheelAt;
    float wheel = 0;
    std::vector<Hit> hits;
    ImFont* uiFont[5]{};
    int capture = 0, arm = 0, splitter = 0;
    bool shown = true;
};

struct Info {
    const float *ac, *tc;
    float a, y, hv, on, pr;
    std::string v;
};
}
