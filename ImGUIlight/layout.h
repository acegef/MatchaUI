#pragma once
#include "UI/ui.h"
#include "config.h"

using Microsoft::WRL::ComPtr;

void layout();
void theme();
void events();

void aiming(ui::El page);
void credits(ui::El page);
void window(ui::El screen);
void world(ui::El page);
void player(ui::El page);
void scripts(ui::El page);
void lists(ui::El page);
void bots(ui::El page);
void themes(ui::El page);
void chat(ui::El page);
void iconBar(ui::El screen);
void newTab(ui::El page);
