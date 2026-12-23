#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 index9C;
    s16 handle9E;
    u8 padA0[0x1A0 - 0xA0];
    s16 seen1A0;
    s16 seen1A2;
} Ctl;

/* One 0xA88-byte element of the array Game holds at 0x8. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0xA88 - 0x6C];
} Entry8;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0x8];
    Entry8 *entries8;
    u8 padC[0xA88 - 0xC];
    u32 flagsA88;
    u8 padA8C[0xA90 - 0xA8C];
    u32 flagsA90;
    u8 padA94[0xA98 - 0xA94];
    u32 flagsA98;
    u8 padA9C[0x19E8 - 0xA9C];
    GameVec3 position19E8;
    u8 pad19F4[0x52484 - 0x19F4];
    f32 value52484;
    u8 pad52488[0x5248C - 0x52488];
    f32 value5248C;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

void fn_8018E5C4(s32, s32, s32);
s32 fn_80189E50(s32, void *);
s32 fn_80005378(s32, s32, f32);
void fn_80005490(s32);

/* Raises entry index9C to y 1100 after flag 0x80000000 of flagsA90 is set, or lowers it to y 0
 * after flag 0x40000000; each flag clears the other. */
void fn_8015924C(Ctl *e)
{
    f32 step = GW->value52484;
    GameEntity *player = &lbl_802C6280;
    Entry8 *entry = &GW->entries8[e->index9C];

    fn_8018E5C4(2, 0, 4);
    if (GW->position19E8.y < entry->position60.y) {
        GW->flagsA98 |= 0x200;
    } else {
        GW->flagsA98 &= ~0x200;
    }
    if (fn_80189E50(0, &player->vector19C) != 0) {
        GW->flagsA88 |= 0x02000000;
    }
    if (GW->flagsA90 & 0x80000000) {
        if (e->seen1A0 == 0) {
            GW->flagsA90 &= ~0x40000000;
            e->state91 = 1;
            e->seen1A0 = 1;
            if (e->handle9E == -1) {
                e->handle9E = fn_80005378(2, -1, 10.0f);
            }
        }
    } else {
        e->seen1A0 = 0;
    }
    if (GW->flagsA90 & 0x40000000) {
        if (e->seen1A2 == 0) {
            GW->flagsA90 &= ~0x80000000;
            e->state91 = 2;
            e->seen1A2 = 1;
            if (e->handle9E == -1) {
                e->handle9E = fn_80005378(2, -1, 10.0f);
            }
        }
    } else {
        e->seen1A2 = 0;
    }
    switch (e->state91) {
    case 0:
        break;
    case 1:
        entry->position60.y += GW->value5248C * step;
        if (entry->position60.y >= 1100.0f) {
            entry->position60.y = 1100.0f;
            e->state91 = 0;
            fn_80005490(e->handle9E);
            e->handle9E = -1;
        }
        break;
    case 2:
        entry->position60.y -= GW->value5248C * step;
        if (entry->position60.y <= 0.0f) {
            entry->position60.y = 0.0f;
            e->state91 = 0;
            fn_80005490(e->handle9E);
            e->handle9E = -1;
        }
        break;
    }
}
