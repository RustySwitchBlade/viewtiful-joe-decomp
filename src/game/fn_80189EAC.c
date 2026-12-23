#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[4];
    void *matrix;
    u8 pad30[0x30];
} Area;

typedef struct AreaFlags {
    u8 pad0[0xAB0];
    u32 inside[2];
    u32 previous[2];
    u32 disabled[2];
} AreaFlags;

extern GameEntity lbl_802C6280;
s32 fn_800DDBAC(s32 kind, GameEntity *entity, Area **areas, s16 *count);
s32 fn_800DE5C4(GameVec3 *point, void *matrix, GameVec3 *center, GameVec3 *rotation, GameVec3 *extent);

void fn_80189EAC(void)
{
    GameEntity *player = &lbl_802C6280;
    Area *areas;
    s16 count;
    Area *area;
    s16 i;
    s32 word;
    u32 mask;
    u32 *disabled;
    u32 *inside;

    i = 0;
    ((AreaFlags *)lbl_803381B0)->previous[0] = ((AreaFlags *)lbl_803381B0)->inside[0];
    ((AreaFlags *)lbl_803381B0)->previous[1] = ((AreaFlags *)lbl_803381B0)->inside[1];
    fn_800DDBAC(7, player, &areas, &count);
    for (area = areas; area < areas + count; area++, i++) {
        if (area->flags & 1) {
            word = (i >> 5) << 2;
            mask = 0x80000000 >> (i & 31);
            disabled = ((AreaFlags *)lbl_803381B0)->disabled;
            if (*(u32 *)((u8 *)disabled + word) & mask) {
                inside = ((AreaFlags *)lbl_803381B0)->inside;
                *(u32 *)((u8 *)inside + word) &= ~mask;
            } else if (fn_800DE5C4(&player->vector19C, area->matrix, &area->center, &area->rotation,
                                  &area->extent)) {
                inside = ((AreaFlags *)lbl_803381B0)->inside;
                *(u32 *)((u8 *)inside + word) |= mask;
            } else {
                inside = ((AreaFlags *)lbl_803381B0)->inside;
                *(u32 *)((u8 *)inside + word) &= ~mask;
            }
        }
    }
}
