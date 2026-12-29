#pragma once
#include "props.h"

#define CFG(x) #x, config.x

namespace ui {
struct Look : Props<Look> {
    Element f;
    unsigned long long m = 0;

    Look() { f.x = f.y = f.w = f.h = 0; }
    Element& at(size_t o);
    Look& x(float v) { return put(&Element::x, v); }
    Look& y(float v) { return put(&Element::y, v); }
    Look& w(float v) { return put(&Element::w, v); }
    Look& h(float v) { return put(&Element::h, v); }
    Look& color(const char* v) { return hue(&Element::color, v); }
};

struct El : Props<El> {
    int id = 0, tabs = 0, tab = 0;

    El(int i = 0, int t = 0, int n = 0) : id(i), tabs(t), tab(n) {}
    Element& at(size_t o);

    El addFrame(const char* name);
    El addText(const char* name);
    El addIcon(const char* name);
    El addLine(const char* name);
    El addSection(const char* name);
    El addSidebar(const char* name);
    El addTabs(const char* name);
    El addButton(const char* name);
    El addToggle(const char* name);
    El addSlider(const char* name);
    El addRange(const char* name);
    El addDropdown(const char* name);
    El addInput(const char* name);
    El addKeybind(const char* name);
    El addColor(const char* name);
    El addDragbar(const char* name);
    El addKeybinds(const char* name);
    El addToast(const char* name);
    El addFiles(const char* name);
    El addCode(const char* name);
    El addLog(const char* name);
    El addSplitter(const char* name);

    El& at(float x, float y);
    El& size(float w, float h = 0);
    El& text(const char* v);
    El& color(const char* v);
    El& style(const char* v);
    El& side(const char* v);
    El& pageName(bool v = true);

    El& bind(const char* n, bool& v);
    El& bind(const char* n, int& v);
    El& bind(const char* n, float& v);
    El& bind(const char* n, float (&v)[2]);
    El& bind(const char* n, float (&v)[4]);
    El& bind(const char* n, std::string& v);
    template <size_t N> El& bind(const char* n, bool (&v)[N]) { return choices(n, v, (int)N); }
    El& choices(const char* n, bool* v, int count);
    El& key(const char* n, int& v);
    El& hold();
    El& swatch(const char* n, float (&v)[4]);
    El& textFrom(const char* n, bool& v);
    El& textFrom(const char* n, int& v);
    El& textFrom(const char* n, float& v);
    El& textFrom(const char* n, std::string& v);
    El& visibleWhen(const char* n, bool& v);
    El& enabledWhen(const char* n, bool& v);

    El& options(std::vector<const char*> v);
    El addTab(const char* name, const char* icon = "", const char* category = "");
    El& folder(const char* v);
    El& content(const char* v);
    El& open(const char* tab);

    El& opens(const char* name);
    El& opensPopup(const char* name);
    El& opensTab(const char* name);
    El& minimizes();
    El& closes();
    El& toggles(const char* n, bool& v);
    El& clears(const char* name);
    El& part(const char* name, const Look& v);
};

using Handler = std::function<void(const std::string&)>;

Theme& theme();
void part(const char* name, const Look& v);
void setting(const char* n, bool& v);
void setting(const char* n, int& v, bool key = false);
void setting(const char* n, float& v);
void setting(const char* n, float (&v)[2]);
void setting(const char* n, float (&v)[4]);
void setting(const char* n, std::string& v);
void choices(const char* n, bool* v, int count);
template <size_t N> void setting(const char* n, bool (&v)[N]) { choices(n, v, (int)N); }
void hex(float (&c)[4], const char* v);
int font(const char* file, float scale = 0);
void style(const char* control, const char* v);

void on(const char* name, Handler f);
void onAny(std::function<void(const std::string&, const std::string&)> f);

void openConsole();
void print(const char* format, ...);
std::string keyName(int key);

bool start(HWND h, ID3D11Device* d, ID3D11DeviceContext* c, void (*make)());
void draw();
bool input(HWND h, UINT m, WPARAM w, LPARAM l);
bool wantsMouse();
void hover(int x, int y);
int windowAction();
void stop();

void show(bool v);
bool shown();
void notify(const char* title, const char* text);
void log(const char* name, const char* text, int level = 0);
void clear(const char* name);
std::string text(const char* name);
void setText(const char* name, const char* v);
void words(const char* v);
Setting* find(const char* name);
float get(const char* name, int i = 0);
void set(const char* name, int i, float v);
}
