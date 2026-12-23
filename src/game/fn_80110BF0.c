#include "types.h"

f32 cosf(f32);

typedef struct SpriteInfo {
    u8 pad0[0x30];
    f32 baseY;
} SpriteInfo;

typedef struct Sprite {
    u8 pad0[0x44];
    f32 y;
    u8 pad48[0xA8 - 0x48];
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    u8 padB8[0x114 - 0xB8];
    SpriteInfo info;
} Sprite;

typedef struct Menu {
    u8 pad0[0xA4];
    f32 angle;
    u8 padA8[0x158 - 0xA8];
    Sprite *sprites[1];
} Menu;

/* Tints a run of the menu's sprites; mode 0 also bobs them, mode 1 puts them back at rest. */
void fn_80110BF0(Menu *menu, s32 first, s32 count, f32 red, f32 green, f32 blue, f32 alpha, s32 mode)
{
    s16 i;

    menu->angle -= 0.08726646f;
    while (menu->angle >= 3.1415927f) {
        menu->angle -= 6.2831855f;
    }
    while (menu->angle <= -3.1415927f) {
        menu->angle += 6.2831855f;
    }
    for (i = 0; i < count; i++) {
        Sprite *sprite = menu->sprites[first + i];

        if (sprite != NULL) {
            SpriteInfo *info = &sprite->info;

            sprite->red = red;
            sprite->green = green;
            sprite->blue = blue;
            sprite->alpha = alpha;
            switch (mode) {
            case 0:
                sprite->y = cosf(i * 0.5235988f + menu->angle) * 10.0f + info->baseY;
                break;
            case 1:
                sprite->y = info->baseY;
                break;
            }
        }
    }
}
