#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[0x38];
} Area;

typedef struct AreaState {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xAE8 - 0xA74];
    u32 insideBits[2];
    u8 padAF0[0x1DE8 - 0xAF0];
    Area *areas[2];
    s8 areaIndices[2];
    s8 areaCount;
} AreaState;

#define AREA_STATE ((AreaState *)lbl_803381B0)

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);

/* Collects up to two enabled areas that contain the point, and keeps one bit per area. */
void fn_801A86EC(GameVec3 *point)
{
    Area *areas;
    s16 count;
    Area *area;
    s16 i;

    if (AREA_STATE->flagsA70 & 0x80000) {
        return;
    }
    fn_800DDBAC(6, NULL, &areas, &count);
    AREA_STATE->areaCount = 0;
    for (i = 0; i < count; i++) {
        area = &areas[i];
        if ((area->flags & 1) && area->center.x - area->extent.x <= point->x &&
            point->x <= area->center.x + area->extent.x &&
            area->center.y - area->extent.y <= point->y &&
            point->y <= area->center.y + area->extent.y &&
            area->center.z - area->extent.z <= point->z &&
            point->z <= area->center.z + area->extent.z) {
            AREA_STATE->areas[AREA_STATE->areaCount] = area;
            AREA_STATE->areaIndices[AREA_STATE->areaCount] = i;
            AREA_STATE->areaCount++;
            AREA_STATE->insideBits[i >> 5] |= 0x80000000 >> (i & 31);
            if (AREA_STATE->areaCount > 1) {
                break;
            }
        } else {
            AREA_STATE->insideBits[i >> 5] &= ~(0x80000000 >> (i & 31));
        }
    }
}

/* Makes the numbered area the only current one, if it is enabled. */
void fn_801A8898(s32 index)
{
    Area *areas;
    s16 count;
    Area *area;

    fn_800DDBAC(6, NULL, &areas, &count);
    area = &areas[index];
    if (area->flags & 1) {
        AREA_STATE->areas[0] = area;
        AREA_STATE->areaIndices[0] = index;
        AREA_STATE->areaCount = 1;
    }
}

/* Appends the numbered area to the current ones, if it is enabled. */
void fn_801A8904(s32 index)
{
    Area *areas;
    s16 count;
    Area *area;

    fn_800DDBAC(6, NULL, &areas, &count);
    area = &areas[index];
    if (area->flags & 1) {
        AREA_STATE->areas[AREA_STATE->areaCount] = area;
        AREA_STATE->areaIndices[AREA_STATE->areaCount] = index;
        AREA_STATE->areaCount++;
    }
}
