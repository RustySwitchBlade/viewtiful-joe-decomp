#include "game.h"

typedef struct {
    u8 valueD8;
    u8 valueD9;
    s8 modeC8C;
    u8 valueC8D;
    s8 result;
} TableEntry;

/* The state that fn_8000BA48 runs. */
typedef struct {
    s8 step;
    s8 frames;
    s8 count;
    s8 index;
    void *first;
    void *second;
} SpriteState;

/* The fields of Game used here. */
typedef struct {
    u8 pad000[0xD8];
    u8 valueD8;
    u8 valueD9;
    u8 pad0DA[0x160 - 0xDA];
    u8 value160;
    u8 pad161[0xC8C - 0x161];
    u8 modeC8C;
    u8 valueC8D;
} GameView;

extern TableEntry lbl_80213F00[43];
extern SpriteState lbl_80263660;

/* Unless fn_8000BA48's sequence is running, sets its index to a number from the table entry that matches the
   game's C8C/C8D and the copies fn_8000BD5C last made of them in D8/D9. The argument is used if no entry
   matches. Result -1 sets flag 0x400000, which keeps fn_8000BA48 from running. */
void fn_8000BE1C(s32 fallback) {
    GameView *game;
    TableEntry *entry;
    s32 result;
    s32 count;
    s8 mode;

    if (lbl_80263660.step != 0) {
        return;
    }
    game = (GameView *)lbl_803381B0;
    entry = lbl_80213F00;
    result = 0;
    mode = game->modeC8C;
    count = 43;
    do {
        if (entry->modeC8C == mode && entry->valueC8D == game->valueC8D
            && entry->valueD8 == game->valueD8 && entry->valueD9 == game->valueD9) {
            result = entry->result;
            break;
        }
        entry++;
    } while (--count != 0);
    if (result == -1) {
        u32 *flags = &lbl_803381B4;

        *flags |= 0x400000;
    } else if (result == -2) {
        result = 3;
        if (game->value160 == 0) {
            result = 5;
        }
    } else if (game->modeC8C == 8) {
        if (result == 0) {
            result = 1;
        }
    } else if (result == 0) {
        result = fallback;
    }
    lbl_80263660.index = result - 1;
}
