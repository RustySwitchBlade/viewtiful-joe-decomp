#include "game.h"

typedef struct Item {
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
} Item;

typedef struct Pickups {
    u8 pad0[0x7BA];
    u16 counts[8];
    u8 pad7CA[0x9D8 - 0x7CA];
    u32 taken[8][4];
    u8 padA58[0xC8C - 0xA58];
    u8 stageC8C;
    s8 areaC8D;
    u8 padC8E[0x1E3C - 0xC8E];
    u8 state[0x94];
    u8 pad1ED0[0x1EF4 - 0x1ED0];
    Item *items;
    u16 shown;
} Pickups;

#define P ((Pickups *)lbl_803381B0)

s32 fn_800E2BD4(f32, f32, f32, s16, s32, s32, s32);

void fn_800E2AB4(void)
{
    Pickups *p = P;
    u8 *state = p->state;
    s32 area = p->areaC8D;
    Item *item;
    s16 i;

    if ((*(u32 *)&p->stageC8C & 0xFFFF0000) == 0x03030000) {
        area = 0;
    }
    if (state[0x90] == 0) {
        p->shown = 0;
        p->counts[area] = 0;
        for (i = 0; i < 0x80; i++) {
            item = &P->items[i];
            if (item->flags & 1) {
                p->counts[area]++;
                if (!(P->taken[area][i >> 5] & (0x80000000 >> (i & 0x1F)))) {
                    if (fn_800E2BD4(item->x, item->y, item->z, i, item->flags >> 28, 0, 0)) {
                        P->shown++;
                    }
                }
            }
        }
        state[0x90]++;
    }
}
