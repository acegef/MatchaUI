#include "draw.h"

namespace ui {
int folderIcon(int i) { return i ? 0x1E25A : 0x1E219; }

void listFolder(const std::wstring& p, const std::string& a, int n, std::vector<std::string>& o) {
    WIN32_FIND_DATAW w;
    HANDLE h = FindFirstFileW((p + L"\\*").c_str(), &w);
    if (h == INVALID_HANDLE_VALUE) return;
    std::vector<std::string> f;
    do {
        if (w.cFileName[0] == '.' || (w.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_REPARSE_POINT))) continue;
        auto e = a + narrow(w.cFileName);
        if (w.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            o.push_back(e + "/");
            if (n < 4 && o.size() < 500) listFolder(p + L"\\" + w.cFileName, e + "/", n + 1, o);
        } else f.push_back(e);
    } while (FindNextFileW(h, &w) && o.size() + f.size() < 500);
    FindClose(h);
    o.insert(o.end(), f.begin(), f.end());
}

std::vector<std::string> fileList(Doc& d, State& st, const Item& e, bool lv) {
    std::vector<std::string> v;
    if (*e.folder && lv) {
        auto& l = st.listing[e.id];
        if (!l.t || GetTickCount64() - l.t > 2000) l.v.clear(), listFolder(wide(e.folder), "", 0, l.v), l.t = GetTickCount64();
        return l.v;
    }
    auto i = d.text.find(e.id);
    if (i == d.text.end()) return v;
    std::string c;
    for (char x : i->second + "\n")
        if (x == '\n') {
            if (!c.empty()) v.push_back(c);
            c.clear();
        } else if (x != '\r') c += x;
    return v;
}

std::string* codeOf(Doc& d, State& st, const Element& f) {
    int a = openTabOf(d, st, f);
    return &d.text[a ? a : f.id];
}

void openFile(Doc& d, State& st, const Element& f, const std::string& p) {
    for (auto& e : d.items)
        if (e.ow == f.id && p == e.folder) {
            st.openTab[f.id] = e.id;
            return;
        }
    FILE* h = _wfopen(wide(p).c_str(), L"rb");
    std::string s;
    if (h) {
        char b[4096];
        for (size_t n; s.size() < 1 << 20 && (n = fread(b, 1, 4096, h));) s.append(b, n);
        fclose(h);
    }
    Item n;
    n.id = nextId(d), n.ow = f.id;
    for (auto& e : d.items)
        if (e.ow == f.id) n.icon = e.icon;
    auto q = p.find_last_of("/\\");
    snprintf(n.name, 32, "%.31s", p.c_str() + (q == p.npos ? 0 : q + 1));
    snprintf(n.folder, 128, "%.127s", p.c_str());
    d.items.push_back(n);
    d.text[n.id] = s.substr(0, s.find('\0'));
    st.openTab[f.id] = n.id;
}

void Draw::files(const Element& f) {
    auto& th = d.th;
    float a = f.opacity, y = f.y, R0 = th.rowHeight, m = -f.h;
    long long key = (long long)f.id << 32 | 0x7ffffffe;
    float sv = st.scrollNow[key];
    clip(f.x, f.y, f.w, f.h);
    y -= sv;
    for (auto& e : d.items) {
        if (e.ow != f.id) continue;
        ci = e.id;
        bool op = !st.folded[e.id];
        if (hit(e.id + (1 << 20), f.x, y, f.w, R0 + 4)) st.folded[e.id] = op, op = !op;
        float hv = anim(e.id * 64 + 8, hovered() ? 1.f : 0.f), e1 = anim(e.id * 64 + 7, op ? 1.f : 0.f);
        drawBox(pItem, shape(f.x, y, f.w, R0 + 4, th.text, a * .04f * hv, f.itemRadius), shape(f.x, y, f.w, R0 + 4, th.text, a * .04f * hv, f.itemRadius), e1, hv);
        float x = f.x + 12;
        if (e.icon) x += drawIcon(pItemIcon, e.icon, x, y + R0 / 2 + 2, th.textSize + 1, th.text, a, hv) + 9;
        Element t = font(f.titleSize ? f.titleSize : th.textSize, 0, th.text, a);
        drawText(pItemLabel, x, y + R0 / 2 + 2, t, t, e1, hv, e.name);
        y += R0 + 4;
        if (f.edgeLine) drawLine(pEdge, f.x, y, f.w, 1, th.line, a), y += 3;
        if (op) {
            auto v = fileList(d, st, e, lv);
            int n = 0;
            std::string cl;
            for (auto& q : v) {
                int dp = (int)std::count(q.begin(), q.end(), '/');
                bool dir = !q.empty() && q.back() == '/';
                if (dir) dp--;
                if (!cl.empty() && !q.compare(0, cl.size(), cl)) continue;
                cl.clear();
                n++;
                float h = R0 - 2, X = f.x + 28 + dp * 16;
                int id = (int)(std::hash<std::string>()(q) & 0x3ffffff) | 0x40000000;
                bool sl = st.search[f.id] == q;
                if (y + h > f.y && y < f.y + f.h) {
                    ImGui::PushID(lv ? e.id : 0);
                    bool c = hit(id, f.x, y, f.w, h);
                    ImGui::PopID();
                    float g = hovered() ? 1.f : 0.f;
                    if (c) {
                        if (dir) st.folders[q] = !st.folders[q];
                        else {
                            st.search[f.id] = q;
                            auto pa = std::string(e.folder) + (*e.folder ? "/" : "") + q;
                            st.events.push_back({*f.event ? f.event : f.name, pa, f.id});
                            if (auto c0 = find(d, f.opens); c0 && c0->kind == kCode) openFile(d, st, *c0, pa);
                        }
                    }
                    drawBox(pFill, shape(f.x + 4, y, f.w - 8, h, th.text, a * .04f * g, f.itemRadius), shape(f.x + 4, y, f.w - 8, h, th.text, a * .09f, f.itemRadius), sl, g);
                    auto nm = dir ? q.substr(0, q.size() - 1) : q;
                    nm = nm.substr(nm.find_last_of('/') + 1);
                    drawIcon(pFileIcon, dir ? folderIcon(1) : folderIcon(0), X, y + h / 2, th.textSize, th.muted, a, g);
                    drawText(pFile, X + th.textSize + 7, y + h / 2, font(th.textSize - .5f, 0, th.muted, a), font(th.textSize - .5f, 0, th.text, a), sl, g, nm, 0, f.x + f.w - X - th.textSize - 20);
                }
                y += h;
                if (dir && st.folders[q]) cl = q;
            }
            if (!n) drawText(pEmpty, f.x + 28 + (e.icon ? 0 : -8), y + R0 / 2 + 4, font(th.textSize, 0, th.muted, a * .7f), *f.hint ? f.hint : "Empty"), y += R0 + 8;
            y += 6;
        }
        ci = 0;
    }
    m += y + sv - f.y;
    unclip();
    scroll(key, f.x, f.y, f.w, f.h, m);
    if (m > 0) bar(key, f.x + f.w - 5, f.y, f.h, m, a);
}
}
