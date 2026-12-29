#include "layout.h"

void layout() {
    ui::El screen;
    theme();
    window(screen);
    iconBar(screen);
    events();
}
