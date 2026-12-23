#include "game.h"

typedef struct Vec { f32 x, y, z; } Vec;
/* The fields of an entry that this file touches. */
typedef struct Item {
    u8 pad0[0x10];
    u32 flags10;
    s32 kind14;
    Vec points[4];
    u8 pad48[0x4B - 0x48];
    u8 byte4B;
    u8 pad4C[0x5C - 0x4C];
    s32 flags5C;
    s16 id60;
    u8 pad62[0x74 - 0x62];
} Item;
s32 fn_800D31B8(Vec *, s32);
void fn_800D3268(void *, void *, s32, s32);
void fn_80009CB8(void);
void fn_80009F60(void);
void fn_8000A090(void);
void fn_8000A1E0(void);

void fn_801A45EC(void)
{
    s16 counts[4] = {2, 3, 4, 4};
    Vec sum;
    void *values[4] = {fn_80009CB8, fn_80009F60, fn_8000A090, fn_8000A1E0};
    s16 i, j;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xA80) & 0x4000) return;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xA80) & 0x40) return;
    for (i = 0; i < *(u32 *)((u8 *)lbl_803381B0 + 0x48); i++) {
        Item *item = &(*(Item **)((u8 *)lbl_803381B0 + 0x14))[i];
        s32 id;
        s32 flags;
        if ((item->flags10 & 5) != 5) continue;
        if (item->id60 == -1) {
            sum.x = 0.0f;
            sum.y = 0.0f;
            sum.z = 0.0f;
            for (j = 0; j < counts[item->kind14]; j++) {
                sum.x += item->points[j].x;
                sum.y += item->points[j].y;
                sum.z += item->points[j].z;
            }
            sum.x /= j;
            sum.y /= j;
            sum.z /= j;
            id = fn_800D31B8(&sum, 1);
        } else {
            id = item->id60;
        }
        flags = item->flags5C;
        if (flags == -1) {
            flags = 1;
            if (item->byte4B != 0xFF) flags = 0x10001;
        }
        fn_800D3268(item, values[item->kind14], id, flags);
    }
}
