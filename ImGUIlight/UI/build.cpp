#include "app.h"

namespace ui {
struct Link {
    int id, k;
    std::string n;
};
static std::vector<Link> links;

static int next() {
    static int n;
    return ++n;
}

static int pick(std::initializer_list<const char*> l, const char* v) {
    int i = 0;
    for (auto e : l) {
        if (!_stricmp(e, v)) return i;
        i++;
    }
    return -1;
}

int choice(std::initializer_list<const char*> l, const char* v) { return std::max(0, pick(l, v)); }

template <size_t N> static void copy(char (&a)[N], const char* v) { snprintf(a, N, "%s", v); }

void hex(float (&c)[4], const char* v) {
    unsigned n = strtoul(v + (*v == '#'), 0, 16);
    if (strlen(v) < 8) n = n << 8 | 255;
    for (int i = 0; i < 4; i++) c[i] = (n >> (24 - i * 8) & 255) / 255.f;
}

Element& Look::at(size_t o) {
    for (int i = 0; i < pfn; i++)
        if (fields[i].o == o) m |= 1ull << i;
    return f;
}

Element& El::at(size_t) {
    static Element none;
    auto f = find(doc, tab ? tabs : id);
    return f ? *f : none;
}

struct Kind {
    const char* name;
    int icon;
    float w, h;
    int setting;
};

static const Kind kinds[] = {
    {"Frame", 0xE739, 400, 260, -1}, {"Text", 0xE8D2, 200, 25, -1}, {"Icon", 0xE734, 40, 40, -1}, {"Line", 0xE738, 260, 9, -1},
    {"Section", 0xE8A1, 320, 60, -1}, {"Sidebar", 0xE89F, 172, 400, -1}, {"Tabs", 0xE8A4, 400, 40, -1}, {"Button", 0xE815, 140, 34, 1},
    {"Toggle", 0xE73A, 280, 30, 1}, {"Slider", 0xE9E9, 280, 44, 2}, {"Range", 0xE9E9, 280, 44, 3}, {"Dropdown", 0xE70D, 280, 56, 4},
    {"Input", 0xE8AC, 280, 56, 0}, {"Keybind", 0xE765, 280, 30, 6}, {"Color", 0xE790, 280, 30, 5}, {"Drag bar", 0xE7C2, 400, 40, -1}, {"Keybinds", 0xE765, 194, 112, -1}, {"Toast", 0xE7E7, 268, 54, -1}, {"Files", 0xE8B7, 260, 320, -1}, {"Code", 0xE943, 480, 320, -1}, {"Log", 0xE756, 480, 140, -1}, {"Splitter", 0xE784, 8, 300, -1}};

static Element base(int k) {
    Element f;
    f.kind = k, f.w = kinds[k].w, f.h = kinds[k].h;
    auto c = [&](float r, float g, float b, float a) { f.fill[0] = r, f.fill[1] = g, f.fill[2] = b, f.fill[3] = a; };
    if (k == kSection) f.radius[0] = 6, c(.17f, .18f, .19f, 1), f.border = 1, f.strokeWidth = 1, f.stroke[3] = .07f;
    if (k == kSidebar) c(.115f, .112f, .115f, 1);
    if (k == kTabs) c(.1f, .1f, .1f, 0), f.radius[0] = 0;
    if (k == kButton) f.radius[0] = 6, c(.29f, .48f, .75f, 1), f.fontSize = 13.5f, f.align = 1;
    if (k == kIcon) f.fontSize = 24, f.align = 1;
    if (k == kKeybinds || k == kToast) c(.06f, .06f, .07f, 1), f.radius[0] = 6, f.border = 1, f.strokeWidth = 1, f.stroke[3] = .08f, f.shadow = 14, f.shadowY = 5, f.alwaysShow = 1, f.icon = k == kKeybinds ? 0xE765 : 0xE930;
    if (k >= kFiles) f.fill[3] = 0, f.radius[0] = 8;
    if (k == kFiles) f.itemRadius = 6;
    if (k == kCode) f.fontSize = 14, f.search = f.hasKey = 1;
    if (k == kLog) f.fontSize = 13;
    return f;
}
static El add(const El& p, int k, const char* n) {
    Element f = base(k);
    f.id = next();
    f.parent = p.id, f.tabs = p.tabs, f.tab = p.tab;
    copy(f.name, n);
    if (k != kFrame && k != kIcon && k != kLine && k != kDragbar && k != kTabs && k < kFiles) copy(f.text, n);
    if (auto e = find(doc, p.id)) {
        f.x = e->x + 20, f.y = e->y + 20;
        if (k == kDragbar) f.x = e->x, f.y = e->y, f.w = e->w;
    }
    doc.elements.push_back(f);
    return f.id;
}

El El::addFrame(const char* n) { return add(*this, kFrame, n); }
El El::addText(const char* n) { return add(*this, kText, n); }
El El::addIcon(const char* n) { return add(*this, kIcon, n); }
El El::addLine(const char* n) { return add(*this, kLine, n); }
El El::addSection(const char* n) { return add(*this, kSection, n); }
El El::addSidebar(const char* n) { return add(*this, kSidebar, n); }
El El::addTabs(const char* n) { return add(*this, kTabs, n); }
El El::addButton(const char* n) { return add(*this, kButton, n); }
El El::addToggle(const char* n) { return add(*this, kToggle, n); }
El El::addSlider(const char* n) { return add(*this, kSlider, n); }
El El::addRange(const char* n) { return add(*this, kRange, n); }
El El::addDropdown(const char* n) { return add(*this, kDropdown, n); }
El El::addInput(const char* n) { return add(*this, kInput, n); }
El El::addKeybind(const char* n) { return add(*this, kKeybind, n); }
El El::addColor(const char* n) { return add(*this, kColor, n); }
El El::addDragbar(const char* n) { return add(*this, kDragbar, n); }
El El::addKeybinds(const char* n) { return add(*this, kKeybinds, n); }
El El::addToast(const char* n) { return add(*this, kToast, n); }
El El::addFiles(const char* n) { return add(*this, kFiles, n); }
El El::addCode(const char* n) { return add(*this, kCode, n); }
El El::addLog(const char* n) { return add(*this, kLog, n); }
El El::addSplitter(const char* n) { return add(*this, kSplitter, n); }

static Item& last() { return doc.items.back(); }

El& El::at(float x, float y) {
    auto& f = at(0);
    auto p = find(doc, f.parent);
    f.x = x + (p ? p->x : 0), f.y = y + (p ? p->y : 0);
    return *this;
}

El& El::size(float w, float h) {
    auto& f = at(0);
    if (w) f.w = w;
    if (h) f.h = h;
    return *this;
}

El& El::text(const char* v) { return copy(at(0).text, v), *this; }

El& El::color(const char* v) {
    auto& f = at(0);
    f.colorMode = pick({"text", "muted", "accent"}, v);
    if (f.colorMode < 0) f.colorMode = 3, hex(f.color, v);
    return *this;
}

El& El::style(const char* v) {
    auto& f = at(0);
    f.look = f.kind == kToggle ? choice(TOGGLES, v) : f.kind == kDropdown ? choice(DROPDOWNS, v) : choice(SLIDERS, v);
    return *this;
}

El& El::side(const char* v) {
    auto& f = at(0);
    f.side = choice({"left", "right", "full", "free", "bottom"}, v);
    if (f.kind == kSidebar && f.side == 3) f.side = 2;
    return *this;
}

El& El::pageName(bool v) { return at(0).header = v, *this; }

static int reg(const char* n, int t, void* v) {
    for (auto& e : doc.settings)
        if (!strcmp(e.name, n)) return e.id;
    Setting p;
    p.id = next(), p.t = t;
    copy(p.name, n);
    doc.settings.push_back(p);
    vars.push_back(v);
    return p.id;
}

void setting(const char* n, bool& v) { reg(n, 1, &v); }
void setting(const char* n, int& v, bool key) { reg(n, key ? 6 : 4, &v); }
void setting(const char* n, float& v) { reg(n, 2, &v); }
void setting(const char* n, float (&v)[2]) { reg(n, 3, v); }
void setting(const char* n, float (&v)[4]) { reg(n, 5, v); }
void setting(const char* n, std::string& v) { reg(n, 0, &v); }

void choices(const char* n, bool* v, int c) {
    if (auto p = setting(doc, reg(n, 7, v))) p->sl = std::min(c, 64);
}

El& El::bind(const char* n, bool& v) { return at(0).bind = reg(n, 1, &v), *this; }
El& El::bind(const char* n, int& v) { return at(0).bind = reg(n, at(0).kind == kKeybind ? 6 : 4, &v), *this; }
El& El::bind(const char* n, float& v) { return at(0).bind = reg(n, 2, &v), *this; }
El& El::bind(const char* n, float (&v)[2]) { return at(0).bind = reg(n, 3, v), *this; }
El& El::bind(const char* n, float (&v)[4]) { return at(0).bind = reg(n, 5, v), *this; }
El& El::bind(const char* n, std::string& v) { return at(0).bind = reg(n, 0, &v), *this; }
El& El::choices(const char* n, bool* v, int c) {
    at(0).bind = reg(n, 7, v);
    if (auto p = ui::setting(doc, at(0).bind)) p->sl = std::min(c, 64);
    return *this;
}

El& El::key(const char* n, int& v) { return at(0).hasKey = 1, at(0).keyBind = reg(n, 6, &v), *this; }
El& El::swatch(const char* n, float (&v)[4]) { return at(0).hasSwatch = 1, at(0).swatchBind = reg(n, 5, v), *this; }
El& El::textFrom(const char* n, bool& v) { return at(0).textBind = reg(n, 1, &v), *this; }
El& El::textFrom(const char* n, int& v) { return at(0).textBind = reg(n, 4, &v), *this; }
El& El::textFrom(const char* n, float& v) { return at(0).textBind = reg(n, 2, &v), *this; }
El& El::textFrom(const char* n, std::string& v) { return at(0).textBind = reg(n, 0, &v), *this; }
El& El::visibleWhen(const char* n, bool& v) { return at(0).visibleWhen = reg(n, 1, &v), *this; }
El& El::enabledWhen(const char* n, bool& v) { return at(0).enabledWhen = reg(n, 1, &v), *this; }

El& El::hold() {
    auto& f = at(0);
    if (auto p = ui::setting(doc, f.hasKey ? f.keyBind : f.bind)) p->v[1] = 1;
    return *this;
}

static int item(int ow, const char* n) {
    Item i;
    i.id = next(), i.ow = ow;
    copy(i.name, n);
    doc.items.push_back(i);
    return i.id;
}

El& El::options(std::vector<const char*> v) {
    for (auto e : v) item(id, e);
    return *this;
}

El El::addTab(const char* n, const char* ic, const char* cat) {
    int i = item(id, n), p = at(0).parent;
    last().icon = ui::icon(ic);
    copy(last().category, cat);
    return {p, id, i};
}

El& El::folder(const char* v) {
    for (auto& e : doc.items)
        if (e.id == tab) copy(e.folder, v);
    return *this;
}

El& El::content(const char* v) { return doc.text[tab ? tab : id] = v, *this; }
El& El::open(const char* v) { return links.push_back({id, 0, v}), *this; }

El& El::opens(const char* v) { return links.push_back({id, 1, v}), *this; }
El& El::opensPopup(const char* v) { return at(0).action = 1, opens(v); }
El& El::opensTab(const char* v) { return at(0).action = 2, links.push_back({id, 2, v}), *this; }
El& El::minimizes() { return at(0).action = 3, *this; }
El& El::closes() { return at(0).action = 4, *this; }
El& El::toggles(const char* n, bool& v) { return at(0).action = 5, at(0).actionToggle = reg(n, 1, &v), *this; }
El& El::clears(const char* v) { return at(0).action = 6, links.push_back({id, 6, v}), *this; }

static void part(const char* n, const Look& v, int ow, int it) {
    Part p;
    std::string s = n;
    p.ow = ow, p.it = it, p.m = v.m, p.f = v.f;
    if (auto i = s.find(':'); i != s.npos) p.s = choice({"normal", "on", "hover", "pressed", "disabled"}, s.c_str() + i + 1), s.resize(i);
    if (auto i = s.find('.'); i != s.npos) p.kind = pick(KINDS, s.substr(0, i).c_str()), s = s.substr(i + 1);
    p.p = pick(PARTS, s.c_str());
    if (p.p >= 0) doc.parts.push_back(p);
}

void part(const char* n, const Look& v) { part(n, v, 0, 0); }
El& El::part(const char* n, const Look& v) { return ui::part(n, v, tab ? tabs : id, tab), *this; }

static void link(const Link& e) {
    auto f = find(doc, e.id);
    if (e.k == 0) {
        for (auto& i : doc.items)
            if (i.ow == e.id && e.n == i.name && !f->open) f->open = i.id;
        return;
    }
    if (e.k == 2) {
        for (auto& i : doc.items) {
            auto o = find(doc, i.ow);
            if (!f->actionTab && o && (o->kind == kSidebar || o->kind == kTabs) && (e.n == i.name || e.n == std::string(o->name) + "/" + i.name)) f->actionTab = i.id;
        }
        return;
    }
    for (auto& o : doc.elements) {
        bool ok = e.k == 6 ? o.kind == kLog || o.kind == kCode || o.kind == kInput : o.kind == (f->kind == kFiles ? kCode : kFrame);
        if (!f->opens && ok && e.n == o.name) f->opens = o.id;
    }
}

static void walk(std::vector<Element>& o, int p) {
    for (auto& e : doc.elements)
        if (e.parent == p) o.push_back(e), walk(o, e.id);
}

void finish() {
    for (auto& e : links) link(e);
    links.clear();
    std::vector<Element> o;
    walk(o, 0);
    doc.elements = o;
    layout(doc);
}

Theme& theme() { return doc.th; }

void style(const char* k, const char* v) {
    if (!strcmp(k, "toggle")) doc.th.toggle = choice(TOGGLES, v);
    if (!strcmp(k, "slider")) doc.th.slider = choice(SLIDERS, v);
    if (!strcmp(k, "dropdown")) doc.th.dropdown = choice(DROPDOWNS, v);
    if (!strcmp(k, "font")) doc.th.systemFont = choice(FONTS, v);
}
}
