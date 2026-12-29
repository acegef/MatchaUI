#include "app.h"
#include <cstdarg>

namespace ui {
static HANDLE out;
static bool made;

void openConsole() {
    if (out) return;
    out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetFileType(out) != FILE_TYPE_UNKNOWN || !AllocConsole()) return;
    made = true;
    SetConsoleTitleW(L"Test output");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), ENABLE_EXTENDED_FLAGS);
    out = GetStdHandle(STD_OUTPUT_HANDLE);
}

void closeConsole() {
    if (made) FreeConsole();
    made = false;
    out = 0;
}

void print(const char* f, ...) {
    if (!out) return;
    char b[2048];
    va_list a;
    va_start(a, f);
    int n = vsnprintf(b, sizeof b - 1, f, a);
    va_end(a);
    DWORD w = (DWORD)std::clamp(n, 0, (int)sizeof b - 2);
    b[w++] = '\n';
    WriteFile(out, b, w, &w, 0);
}
}
