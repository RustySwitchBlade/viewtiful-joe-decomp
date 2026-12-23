#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[4];
    u32 matrix;
    u8 pad30[0x30];
} Area;

typedef struct AreaEntity {
    u8 pad0[0x97];
    u8 state97;
    u8 pad98[0x19C - 0x98];
    GameVec3 point;
    u8 pad1A8[0xB7C - 0x1A8];
    u32 areaBits[2];
    u32 previousAreaBits[2];
} AreaEntity;

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
s32 fn_800DE5C4(void *point, u32 matrix, GameVec3 *center, GameVec3 *rotation, GameVec3 *extent);

/* For each entity whose state97 is 1 or 3: keeps the old area bits, then sets or clears the bit of every active area by whether the area contains the entity's point. */
void fn_80189FC4(void)
{
    AreaEntity *list[256];
    s16 count;
    Area *areas;
    AreaEntity *entity;
    Area *area;
    u32 *bits;
    s32 n;
    s16 i;
    s16 k;
    u32 w0;
    u32 w1;

    fn_800DDBAC(7, NULL, &areas, &count);
    n = fn_800EA708(list, 3, 0x80);
    for (i = 0; i < n; i++) {
        entity = list[i];
        if (entity->state97 == 1 || entity->state97 == 3) {
            bits = entity->areaBits;
            w0 = bits[0];
            w1 = bits[1];
            entity->previousAreaBits[0] = w0;
            entity->previousAreaBits[1] = w1;
            k = 0;
            for (area = areas; area < areas + count; area++) {
                if (area->flags & 1) {
                    if (fn_800DE5C4(&entity->point, area->matrix, &area->center, &area->rotation, &area->extent)) {
                        entity->areaBits[k >> 5] |= 0x80000000 >> (k & 31);
                    } else {
                        entity->areaBits[k >> 5] &= ~(0x80000000 >> (k & 31));
                    }
                }
                k++;
            }
        }
    }
}
