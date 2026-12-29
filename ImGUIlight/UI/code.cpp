#include "draw.h"

namespace ui {
static const char* lw = "and break continue do else elseif end false for function goto if in local nil not or repeat return then true until while assert collectgarbage error getmetatable ipairs next pairs pcall print rawequal rawget rawset require select setmetatable tonumber tostring type unpack xpcall string.byte string.char string.find string.format string.gmatch string.gsub string.len string.lower string.match string.rep string.reverse string.split string.sub string.upper table.clear table.clone table.concat table.create table.find table.insert table.remove table.sort table.unpack math.abs math.ceil math.clamp math.cos math.floor math.huge math.max math.min math.pi math.random math.round math.sin math.sqrt coroutine.create coroutine.resume coroutine.wrap coroutine.yield os.clock os.date os.time debug.traceback";

bool wordChar(char c) { return isalnum((unsigned char)c) || c == '_'; }

void suggest(State& st, Complete& a, const std::string& s, int c) {
    int b = c;
    while (b > 0 && (wordChar(s[b - 1]) || s[b - 1] == '.')) b--;
    a.p = s.substr(b, c - b), a.w.clear(), a.i = 0;
    if (a.p.size() < 2 || isdigit((unsigned char)a.p[0])) return;
    auto add = [&](const std::string& w) {
        if (a.w.size() < 8 && w.size() > a.p.size() && !_strnicmp(w.c_str(), a.p.c_str(), a.p.size()) && std::find(a.w.begin(), a.w.end(), w) == a.w.end()) a.w.push_back(w);
    };
    for (auto& e : st.words) add(e);
    auto spl = [&](const char* q, bool dot) {
        for (std::string w;; q++) {
            if (wordChar(*q) || (dot && *q == '.')) w += *q;
            else {
                if (w.size() > 2 || dot) add(w);
                w.clear();
            }
            if (!*q) break;
        }
    };
    spl(lw, true), spl(s.c_str(), false);
}

void Draw::tokens(const std::string& t, bool& bc, const std::function<void(int, size_t, size_t)>& out) {
    static const char* kw = " and break do else elseif end false for function if in local nil not or repeat return then true until while continue int float bool void char const auto static struct class public private using namespace include define import from def pass lambda var let new this null async await try catch throw ";
    size_t i = 0, n = t.size();
    while (i < n) {
        size_t j = i;
        if (bc) {
            j = t.find("]]", i);
            j == t.npos ? j = n : (j += 2, bc = false);
            out(pComment, i, j);
        } else if (!t.compare(i, 4, "--[[")) bc = true, j = i + 4, out(pComment, i, j);
        else if (!t.compare(i, 2, "--") || !t.compare(i, 2, "//") || t[i] == '#') out(pComment, i, j = n);
        else if (t[i] == '"' || t[i] == '\'') {
            for (j++; j < n && t[j] != t[i]; j++) j += t[j] == '\\';
            j = std::min(n, j);
            out(pSymbol, i, i + 1);
            if (j > i + 1) out(pString, i + 1, j);
            if (j < n) out(pSymbol, j, j + 1), j++;
        } else if (isdigit((unsigned char)t[i])) {
            while (j < n && (isalnum((unsigned char)t[j]) || t[j] == '.')) j++;
            out(pDigit, i, j);
        } else if (isalpha((unsigned char)t[i]) || t[i] == '_') {
            while (j < n && (isalnum((unsigned char)t[j]) || t[j] == '_')) j++;
            auto w = " " + t.substr(i, j - i) + " ";
            size_t k = j;
            while (k < n && t[k] == ' ') k++;
            out(strstr(kw, w.c_str()) ? pKeyword : k < n && t[k] == '(' ? pFunction : pValue, i, j);
        } else {
            while (j < n && !isalnum((unsigned char)t[j]) && !strchr("_\"'#", t[j]) && t.compare(j, 2, "--") && t.compare(j, 2, "//")) j++;
            out(pSymbol, i, j = std::max(j, i + 1));
        }
        i = j;
    }
}

void Draw::code(const Element& f) {
    auto& th = d.th;
    float a = f.opacity, y = f.y, x = f.x;
    int ac = openTabOf(d, st, f), rm = 0;
    if (f.hasKey) {
        float h = f.itemSize ? f.itemSize : 32, u = x + 8;
        y += 8;
        for (auto& e : d.items) {
            if (e.ow != f.id) continue;
            bool on = e.id == ac;
            ci = e.id;
            Element t0 = font(th.textSize, 0, th.muted, a), t1 = font(th.textSize, 0, th.text, a);
            float w = textWidth(styled(pItemLabel, t0, t1, on), e.name) + (e.icon ? th.textSize + 8 : 0) + 46;
            bool cx = hit(e.id * 64 + 12, u + w - 26, y + h / 2 - 9, 18, 18), ch = hovered();
            if (cx) rm = e.id;
            if (hit(e.id * 64 + 13, u, y, w, h)) st.openTab[f.id] = e.id;
            float hv = anim(e.id * 64 + 8, hovered() ? 1.f : 0.f), k = anim(e.id * 64 + 7, on ? 1.f : 0.f);
            drawBox(pItem, shape(u, y, w, h, th.text, a * .03f * hv, 7), shape(u, y, w, h, th.text, a * .05f, 7, 0, th.line, a), k, hv);
            float q = u + 12;
            if (e.icon) drawIcon(pItemIcon, e.icon, q, y + h / 2, font(th.textSize, 0, th.muted, a), font(th.textSize, 0, th.text, a), k, hv), q += th.textSize + 8;
            drawText(pItemLabel, q, y + h / 2, t0, t1, k, hv, e.name);
            drawIcon(pClose, 0xE711, u + w - 21, y + h / 2, 8, th.muted, a, ch ? 1.f : 0.f);
            st.hits.push_back({f.id, e.id, u, y, w, h});
            u += w + 6;
            ci = 0;
        }
        if (hit(f.id * 64 + 14, u + 6, y + h / 2 - 11, 22, 22)) {
            Item n;
            for (auto& e : d.items) n.icon = e.ow == f.id ? e.icon : n.icon;
            n.id = nextId(d), n.ow = f.id;
            snprintf(n.name, 32, "Untitled");
            d.items.push_back(n);
            st.openTab[f.id] = ac = n.id;
        }
        drawIcon(pAdd, 0xE710, u + 11, y + h / 2, 12, th.muted, a, hovered() ? 1.f : 0.f);
        y += h + 6;
    }
    if (rm) {
        d.items.erase(std::remove_if(d.items.begin(), d.items.end(), [&](Item& e) { return e.id == rm; }), d.items.end());
        d.text.erase(rm);
        ac = openTabOf(d, st, f);
    }
    float H = f.y + f.h - y, z = f.fontSize, lh = roundf((z * 1.2f + f.gap) * s) / s, gw = f.search ? 42 + f.padding : f.padding;
    static std::string nil;
    auto si = d.text.find(ac ? ac : f.id);
    auto& src = lv ? *codeOf(d, st, f) : si == d.text.end() ? nil : si->second;
    Element mo = font(z, 0, th.text, a);
    mo.font = f.font;
    auto fo = codeFontOf(st, f.id, f.font, z / lh);
    float cw = fo->CalcTextSizeA(lh * s, FLT_MAX, 0, "M").x / s;
    std::vector<std::string> v{""};
    for (char c : src)
        if (c == '\n') v.push_back("");
        else if (c == '\t') v.back() += "    ";
        else if (c != '\r') v.back() += c;
    long long key = (long long)f.id << 32 | 0x7ffffffd;
    float m = v.size() * lh + 20 - H, sv = scroll(key, f.x, y, f.w, H, m);
    if (auto& k = st.complete[f.id]; k.t != ac) k.t = ac, st.cursor[f.id] = 0;
    int cl = st.cursor[f.id];
    clip(f.x, y, f.w, H);
    if (lv) {
        ImGui::PushID(f.id);
        ImGui::SetCursorScreenPos(pos(x + gw, y));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::PushStyleColor(ImGuiCol_ChildBg, 0);
        ImGui::BeginChild("c", {(f.w - gw - 14) * s, H * s}, 0, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground);
        ImGui::PopStyleVar();
        ImGui::PushFont(fo, lh * s);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {0, 0});
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
        for (int c : {ImGuiCol_FrameBg, ImGuiCol_Text, ImGuiCol_ScrollbarBg, ImGuiCol_ScrollbarGrab, ImGuiCol_NavCursor}) ImGui::PushStyleColor(c, 0);
        ImGui::PushStyleColor(ImGuiCol_InputTextCursor, col(th.text));
        ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, col(th.accent, .35f));
        struct Q {
            std::string* s;
            int c, l;
            bool a;
            Complete* k;
            int t, u;
        } q{&src, 0, 0, false, &st.complete[f.id], -1, 0};
        auto& k = *q.k;
        bool ko = !k.w.empty(), kc = false;
        if (ko) {
            int n = (int)k.w.size();
            q.u = ImGui::IsKeyPressed(ImGuiKey_DownArrow) - ImGui::IsKeyPressed(ImGuiKey_UpArrow);
            k.i = std::clamp(k.i + q.u, 0, n - 1);
            auto mp = ImGui::GetIO().MousePos;
            if (mp.x >= k.a.x && mp.y >= k.a.y && mp.x < k.b.x && mp.y < k.b.y) {
                k.i = std::clamp((int)((mp.y - k.a.y - 4 * s) / (lh * s * 1.3f)), 0, n - 1);
                if (ImGui::GetIO().MouseClicked[0]) q.t = k.i, kc = true, ImGui::GetIO().MouseClicked[0] = false;
            }
        }
        float fh = ImGui::GetTextLineHeight();
        ImGui::SetCursorPos({0, (6 - sv) * s});
        auto cb = [](ImGuiInputTextCallbackData* e) {
            auto q = (Q*)e->UserData;
            if (e->EventFlag == ImGuiInputTextFlags_CallbackResize) q->s->resize(e->BufTextLen), e->Buf = q->s->data();
            if (e->EventFlag == ImGuiInputTextFlags_CallbackCharFilter) {
                if (q->k->w.empty() || (e->EventChar != '\t' && e->EventChar != '\n')) return 0;
                q->t = q->k->i;
                return 1;
            }
            if (e->EventFlag == ImGuiInputTextFlags_CallbackAlways) {
                int z = (int)q->k->p.size(), h = e->CursorPos;
                if (q->u && !q->k->w.empty()) e->CursorPos = e->SelectionStart = e->SelectionEnd = q->k->c;
                else if (q->t >= 0 && q->t < (int)q->k->w.size() && h >= z) {
                    auto w = q->k->w[q->t];
                    e->DeleteChars(h - z, z), e->InsertChars(h - z, w.c_str());
                    q->k->w.clear(), q->k->n = e->BufTextLen;
                }
                q->a = true, q->l = (int)std::count(e->Buf, e->Buf + e->CursorPos, '\n'), q->c = e->CursorPos;
            }
            return 0;
        };
        float tw = 0;
        for (auto& e : v) tw = std::max(tw, e.size() * cw);
        ImGui::InputTextMultiline("##t", src.data(), src.capacity() + 1, {std::max((f.w - gw - 14), tw + 60) * s, std::max(H * s, v.size() * fh + 40)}, ImGuiInputTextFlags_AllowTabInput | ImGuiInputTextFlags_CallbackResize | ImGuiInputTextFlags_CallbackAlways | ImGuiInputTextFlags_CallbackCharFilter, cb, &q);
        if (kc) ImGui::GetIO().MouseClicked[0] = true;
        if (q.a) {
            if (cl != q.l || st.caret[f.id] != q.c) {
                float t = q.l * lh, &g = st.scrollTo[key];
                if (t < g) g = t;
                if (t + lh + 14 > g + H) g = t + lh + 14 - H;
            }
            st.cursor[f.id] = cl = q.l, st.caret[f.id] = q.c;
            int n = (int)strlen(src.c_str());
            if (k.n >= 0 && n != k.n && q.c > 0 && q.c <= n && abs(n - k.n) < 3) suggest(st, k, src, q.c);
            else if (n != k.n || q.c != k.c) k.w.clear();
            k.n = n, k.c = q.c;
        } else if (!kc)
            k.w.clear();
        ImGui::PopStyleColor(7);
        ImGui::PopStyleVar(2);
        ImGui::PopFont();
        ImGui::EndChild();
        ImGui::PopStyleColor();
        ImGui::PopID();
    }
    cl = std::min(cl, (int)v.size() - 1);
    if (!lv) cl = f.decimals > 0 ? std::min(f.decimals, (int)v.size()) - 1 : cl;
    bool bc = false;
    float ty = y + 6 - sv;
    drawBox(pCurrentLine, shape(x + gw - 6, ty + cl * lh, f.w - gw - 4, lh, th.text, a * .045f, 0));
    const float hl[6][4] = {{.34f, .73f, .76f, 1}, {.8f, .8f, .82f, 1}, {.42f, .45f, .5f, 1}, {.34f, .73f, .76f, 1}, {.82f, .66f, .45f, 1}, {.6f, .62f, .66f, 1}};
    auto dl = lv ? ImGui::GetWindowDrawList() : l;
    auto sl = l;
    l = dl;
    for (int i = 0; i < (int)v.size(); i++) {
        float u = ty + i * lh + lh / 2;
        bool vs = u > y - lh && u < y + H + lh;
        if (vs && f.search) {
            Element n0 = font(z - 1, 0, th.muted, a * .7f), n1 = font(z - 1, 0, th.text, a);
            drawText(pNumber, x + 28 + f.padding / 2, u, n0, n1, i == cl, 0, std::to_string(i + 1), 1);
        }
        tokens(v[i], bc, [&](int p, size_t b, size_t e) {
            if (!vs) return;
            Element t = font(z, 0, p == pKeyword ? hl[0] : p == pString ? hl[1] : p == pComment ? hl[2] : p == pFunction ? hl[3] : p == pDigit ? hl[4] : p == pSymbol ? hl[5] : th.text, a);
            t = styled(p, t, t);
            auto q = pos(x + gw, u);
            float w = fo->CalcTextSizeA(lh * s, FLT_MAX, 0, v[i].c_str(), v[i].c_str() + b).x;
            q.y -= lh * s / 2;
            l->PushClipRect(pos(x + gw, y), pos(x + f.w - 14, y + H), true);
            int v0 = l->VtxBuffer.Size;
            l->AddText(fo, lh * s, {q.x + w, q.y}, col(t.color, t.opacity), v[i].c_str() + b, v[i].c_str() + e);
            if (t.italic) italic(l, v0, pos(0, u).y);
            l->PopClipRect();
            record(p, x + gw + w / s, u - lh / 2, 30, lh);
        });
    }
    l = sl;
    unclip();
    if (auto& k = st.complete[f.id]; lv && !k.w.empty()) {
        auto g = ImGui::GetForegroundDrawList();
        float w = 0, h = lh * 1.3f, u = ty + (cl + 1) * lh + 4;
        for (auto& e : k.w) w = std::max(w, e.size() * cw + 24);
        size_t c = 0, e = std::min<size_t>(k.c, src.size());
        if (auto q = e ? src.rfind('\n', e - 1) : src.npos; q != src.npos) c = q + 1;
        k.a = pos(x + gw + (e - c - std::min(k.p.size(), e - c)) * cw - 8, u);
        k.b = {k.a.x + w * s, k.a.y + (k.w.size() * h + 8) * s};
        Element r = shape(0, 0, 1, 1, th.control, 1);
        r = styled(pPopup, r, r);
        r.fill[3] = 1;
        g->AddRectFilled(k.a, k.b, col(r.fill), 6 * s);
        g->AddRect(k.a, k.b, col(th.line, 1.5f), 6 * s);
        for (int i = 0; i < (int)k.w.size(); i++) {
            float t = k.a.y + (4 + i * h) * s;
            if (i == k.i) g->AddRectFilled({k.a.x + 4 * s, t}, {k.b.x - 4 * s, t + h * s}, col(th.accent, .3f), 4 * s);
            g->AddText(fo, lh * s, {k.a.x + 12 * s, t + h * s * .5f - lh * s * .5f}, col(th.text), k.w[i].c_str());
        }
    }
    if (f.edgeLine) {
        drawLine(pEdge, x + f.w - 13, y, 1, H - 8, th.line, a * 1.4f);
        drawBox(pIndicator, shape(x + f.w - 13, y + std::min(1.f, (float)cl / std::max<size_t>(1, v.size())) * (H - 20), 12, 3, th.accent, a, 0));
    }
    if (m > 0) bar(key, f.x + f.w - 6, y, H, m, a);
}
}
