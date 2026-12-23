#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct HitArea {
    s32 enabled;
    f32 x4;
    f32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    f32 x18;
    f32 x1C;
    f32 x20;
    f32 x24;
    u8 pad28[4];
    f32 (*mtx)[4];
    u8 pad30[8];
    s32 x38;
    u8 x3C;
    u8 x3D;
    u8 x3E;
    u8 x3F;
    u8 pad40[0x18];
    s32 x58;
    s32 x5C;
} HitArea;

void memset();
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void PSMTXMultVec(f32 (*m)[4], GameVec3 *src, GameVec3 *dst);

HitArea *fn_800DD838(u8 *entity)
{
    HitArea *area = (HitArea *)(entity + 0x300);
    GameVec3 *center = (GameVec3 *)(entity + 0x340);

    memset(area, 0, 0x60);
    area->enabled = 1;
    area->x58 = 15;
    area->x38 = 15;
    area->x3D = 3;
    area->x3C = 1;
    area->x4 = AT(f32, entity, 0xEC) * AT(f32, entity, 0x90) * AT(f32, entity, 0x98) * 0.5f -
               AT(f32, entity, 0xF8) * AT(f32, entity, 0x90) * AT(f32, entity, 0x98);
    area->x8 = -(AT(f32, entity, 0xF0) * AT(f32, entity, 0x94) * AT(f32, entity, 0x98)) * 0.5f +
               AT(f32, entity, 0xFC) * AT(f32, entity, 0x94) * AT(f32, entity, 0x98);
    area->xC = 0.0f;
    area->x10 = 0.0f;
    area->x14 = 0.0f;
    area->x18 = 0.0f;
    area->x1C = AT(f32, entity, 0xEC) * AT(f32, entity, 0x90) * AT(f32, entity, 0x98) * 0.5f;
    area->x20 = AT(f32, entity, 0xF0) * AT(f32, entity, 0x94) * AT(f32, entity, 0x98) * 0.5f;
    area->x24 = area->x1C;
    area->x3E = 0;
    area->x3F = 0;
    area->x5C = 0;
    fn_800EA618(entity + 0x328, NULL, 0);
    PSMTXMultVec(area->mtx, (GameVec3 *)(entity + 0x304), center);
    AT(GameVec3, entity, 0x34C) = *center;
    return area;
}
