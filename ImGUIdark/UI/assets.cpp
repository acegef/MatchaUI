#include "app.h"

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace ui {
std::string file(const char* n) {
    auto m = (HMODULE)&__ImageBase;
    auto r = FindResourceA(m, n, (LPCSTR)RT_RCDATA);
    return r ? std::string((char*)LockResource(LoadResource(m, r)), SizeofResource(m, r)) : "";
}

int asset(const char* n) {
    if (!n || !*n) return -1;
    for (size_t i = 0; i < st.assets.size(); i++)
        if (st.assets[i].name == n) return (int)i;
    auto s = file(n);
    if (s.empty()) return -1;
    Asset a;
    a.name = n;
    a.b.assign(s.begin(), s.end());
    if (isFont(a.b)) a.scale = fontScaleOf(a.b);
    st.assets.push_back(a);
    return (int)st.assets.size() - 1;
}

int font(const char* n, float s) {
    int i = asset(n);
    if (i >= 0 && s) st.assets[i].scale = s;
    return i;
}

int icon(const char* n) {
    static std::map<std::string, int> m;
    if (m.empty()) {
        auto s = file("icons.txt");
        for (size_t i = 0, e; (e = s.find('\n', i)) != s.npos; i = e + 1) {
            auto k = s.find(' ', i);
            m[s.substr(i, k - i)] = strtol(s.c_str() + k, 0, 16);
        }
    }
    if (n[0] == 'U' && n[1] == '+') return strtol(n + 2, 0, 16);
    auto i = m.find(n);
    return i == m.end() ? 0 : i->second;
}
}
