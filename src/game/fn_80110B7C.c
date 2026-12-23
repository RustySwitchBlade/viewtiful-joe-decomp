#include "game.h"

/* The part of a sprite at 0x114. */
typedef struct SpritePart {
    u8 pad0[0x38];
    s16 value38;
} SpritePart;

typedef struct Sprite {
    u8 pad0[0x114];
    SpritePart part114;
} Sprite;

typedef struct Menu {
    u8 pad0[0xD8];
    Sprite *spritesD8[32];
    Sprite *sprites158[16];
} Menu;

/* Zeroes value38 of the menu's sprites and clears its pointers to them. */
void fn_80110B7C(Menu *menu)
{
    Sprite *sprite;
    SpritePart *part;
    s16 i;

    for (i = 0; i < 16; i++) {
        sprite = menu->sprites158[i];
        menu->sprites158[i] = NULL;
        if (sprite != NULL) {
            part = &sprite->part114;
            part->value38 = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        sprite = menu->spritesD8[i];
        menu->spritesD8[i] = NULL;
        if (sprite != NULL) {
            part = &sprite->part114;
            part->value38 = 0;
        }
    }
}
