#include "draw.h"

namespace ui {
std::string utf8(int c) {
    char b[4]{(char)(0xE0 | c >> 12), (char)(0x80 | (c >> 6 & 63)), (char)(0x80 | (c & 63)), 0};
    return b;
}

std::string keyName(int v) {
    if (!v) return "None";
    if (v > 3 && v < 7) return "M" + std::to_string(v - 1);
    static const char* m[] = {"LShift", "RShift", "LCtrl", "RCtrl", "LAlt", "RAlt"};
    if (v >= 160 && v < 166) return m[v - 160];
    UINT s = MapVirtualKeyW(v, 4);
    wchar_t w[32]{};
    char b[96]{};
    GetKeyNameTextW((s & 255) << 16 | (s >> 8 || (v > 0x20 && v < 0x2F) ? 1 << 24 : 0), w, 32);
    WideCharToMultiByte(CP_UTF8, 0, w, -1, b, 96, 0, 0);
    return *b ? b : "Key " + std::to_string(v);
}

std::string keyLower(int v) {
    if (v > 3 && v < 7) return v == 4 ? "mbutton" : v == 5 ? "xbutton1" : "xbutton2";
    auto s = keyName(v);
    for (auto& c : s) c = (char)tolower((BYTE)c);
    return s;
}

std::string number(float v, int n, const char* s) {
    char b[80];
    snprintf(b, 80, "%.*f%s", std::clamp(n, 0, 6), v, s);
    return b;
}

bool isChosen(const Setting& p, int i) { return i < 64 && ((int)p.v[i / 16] >> i % 16 & 1); }

void choose(Setting& p, int i) {
    if (i < 64) p.v[i / 16] = (float)((int)p.v[i / 16] ^ 1 << i % 16);
}

std::string chosenText(Doc& d, const Setting& p) {
    std::string r;
    for (auto& e : d.elements) {
        if (e.kind != kDropdown || e.bind != p.id) continue;
        int n = 0;
        for (auto& i : d.items) {
            if (i.ow != e.id) continue;
            if (p.t == 7 ? isChosen(p, n) : n == (int)p.v[0]) r += (r.empty() ? "" : ", ") + std::string(i.name);
            n++;
        }
        return r.empty() ? "None" : r;
    }
    return number(p.v[0], 0, "");
}

std::string settingText(Doc& d, const Setting& p) {
    if (p.t == 0) return p.s;
    if (p.t == 4 || p.t == 7) return chosenText(d, p);
    if (p.t == 1) return p.v[0] ? "On" : "Off";
    if (p.t == 6) return keyName((int)p.v[0]);
    return number(p.v[0], p.v[0] != floorf(p.v[0]), "");
}

int colorTagSize(const char* p, const char* e) {
    if (*p != '{' || e - p < 3) return 0;
    if (p[2] == '}' && strchr("amt/", p[1])) return 3;
    if (e - p < 9 || p[1] != '#' || p[8] != '}') return 0;
    for (int i = 2; i < 8; i++)
        if (!isxdigit((unsigned char)p[i])) return 0;
    return 9;
}

std::string expand(Doc& d, const std::string& s) {
    if (s.find('{') == s.npos) return s;
    std::string r;
    SYSTEMTIME t;
    GetLocalTime(&t);
    char b[32];
    for (size_t i = 0; i < s.size(); i++) {
        size_t e = s[i] == '{' ? s.find('}', i) : s.npos;
        if (e == s.npos) {
            r += s[i];
            continue;
        }
        auto k = s.substr(i + 1, e - i - 1);
        bool ok = true;
        if (k == "fps") snprintf(b, 32, "%.0f", ImGui::GetIO().Framerate), r += b;
        else if (k == "time") snprintf(b, 32, "%02d:%02d", t.wHour, t.wMinute), r += b;
        else if (k == "date") snprintf(b, 32, "%04d-%02d-%02d", t.wYear, t.wMonth, t.wDay), r += b;
        else {
            ok = false;
            for (auto& p : d.settings)
                if (k == p.name) r += settingText(d, p), ok = true;
        }
        if (ok) i = e;
        else r += s[i];
    }
    return r;
}

std::string labelOf(Doc& d, const Element& f) {
    auto p = setting(d, f.textBind);
    if (!p) return expand(d, f.text);
    if (p->t == 0) return expand(d, p->s);
    if (p->t == 1) return p->v[0] ? "On" : "Off";
    if (p->t == 3) return number(p->v[0], f.decimals, f.unit) + " - " + number(p->v[1], f.decimals, f.unit);
    if (p->t == 6) return keyName((int)p->v[0]);
    if (p->t == 4 || p->t == 7) return chosenText(d, *p);
    return number(p->v[0], f.decimals, f.unit);
}

bool contains(const std::string& a, const char* b) {
    size_t n = strlen(b);
    for (size_t i = 0; i + n <= a.size(); i++)
        if (!_strnicmp(a.c_str() + i, b, n)) return true;
    return false;
}

bool keyDown(int k) {
    DWORD p = 0;
    if (!k) return false;
    GetWindowThreadProcessId(GetForegroundWindow(), &p);
    return p == GetCurrentProcessId() && (GetAsyncKeyState(k) & 0x8000);
}

std::wstring wide(const std::string& s) {
    std::wstring r(std::max(1, MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, 0, 0)), 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &r[0], (int)r.size());
    r.pop_back();
    wchar_t b[1024];
    DWORD n = ExpandEnvironmentStringsW(r.c_str(), b, 1024);
    return n && n < 1024 ? b : r;
}

std::string narrow(const wchar_t* s) {
    std::string r(std::max(1, WideCharToMultiByte(CP_UTF8, 0, s, -1, 0, 0, 0, 0)), 0);
    WideCharToMultiByte(CP_UTF8, 0, s, -1, &r[0], (int)r.size(), 0, 0);
    r.pop_back();
    return r;
}
}
