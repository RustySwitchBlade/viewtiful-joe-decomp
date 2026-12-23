#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[0x38];
} Area;

typedef struct Walker {
    u8 pad0[0x19C];
    GameVec3 position;
    u8 pad1A8[0x2BC - 0x1A8];
    s8 areas[2];
    s8 areaCount;
} Walker;

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);

void fn_801A8990(Walker *walker)
{
    Area *areas;
    s16 count;
    Area *area;
    s16 i;

    fn_800DDBAC(6, NULL, &areas, &count);
    walker->areaCount = 0;
    for (i = 0; i < count; i++) {
        area = &areas[i];
        if ((area->flags & 1) && area->center.x - area->extent.x <= walker->position.x &&
            walker->position.x <= area->center.x + area->extent.x &&
            area->center.y - area->extent.y <= walker->position.y &&
            walker->position.y <= area->center.y + area->extent.y &&
            area->center.z - area->extent.z <= walker->position.z &&
            walker->position.z <= area->center.z + area->extent.z) {
            walker->areas[walker->areaCount] = i;
            if (++walker->areaCount > 1) {
                break;
            }
        }
    }
}
