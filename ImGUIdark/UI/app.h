#pragma once
#include "draw.h"
#include "ui.h"

#define TOGGLES {"theme", "switch", "checkbox", "square", "chip"}
#define DROPDOWNS {"theme", "box", "row"}
#define SLIDERS {"theme", "round", "square", "ring", "row", "thin", "bar"}
#define KINDS {"frame", "text", "icon", "line", "section", "sidebar", "tabs", "button", "toggle", "slider", "range", "dropdown", "input", "keybind", "color", "dragbar", "keybinds", "toast", "files", "code", "log", "splitter"}
#define PARTS {"box", "track", "knob", "dot", "fill", "label", "value", "badge", "row", "field", "check", "key", "swatch", "gear", "arrow", "icon", "title", "message", "line", "topLine", "category", "item", "itemLabel", "itemIcon", "indicator", "logo", "edge", "search", "scrollbar", "popup", "option", "selected", "empty", "fileIcon", "file", "close", "add", "number", "currentLine", "keyword", "string", "comment", "function", "digit", "symbol", "warning", "error"}
#define FONTS {"Segoe UI", "Tahoma", "Verdana", "Arial", "Consolas", "Calibri", "Trebuchet MS", "Bahnschrift"}

namespace ui {
inline Doc doc;
inline State st;
inline std::vector<void*> vars;

int choice(std::initializer_list<const char*> l, const char* v);
int asset(const char* file);
int icon(const char* name);
std::string file(const char* name);
void finish();
void closeConsole();
}
