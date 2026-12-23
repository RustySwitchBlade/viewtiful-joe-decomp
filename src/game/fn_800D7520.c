#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct SpawnList { s8 count; u8 pad1[3]; u8 *items; } SpawnList;

extern SpawnList *lbl_80222D38[][7];
void *memset(void *, int, unsigned long);
void fn_8019CFE4(void *);

void fn_800D7520(void)
{
    Game *game = lbl_803381B0;
    SpawnList *list = lbl_80222D38[AT(s8, game, 0xC8C)][AT(s8, game, 0xC8D)];
    s8 count = 0;
    s8 i;
    u8 *item;
    memset(AT(void *, game, 0x30), 0, AT(s32, game, 0x64) * 0x120);
    AT(s32, lbl_803381B0, 0xC5C) = count;
    if (list != 0) {
        count = list->count;
        item = list->items;
        for (i = 0; i < count; i++) {
            fn_8019CFE4(item);
            item += 0x4C;
        }
    }
}
