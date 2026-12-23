#include "game.h"
#include "game_entity.h"

typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u32 value2C;
    u8 bytes30[4];
    u32 value34;
} HitTable;

/* The field this file uses that GameEntity does not name. */
typedef struct Entity304 {
    u8 pad0[0x304];
    u32 *flags304;
} Entity304;

s32 fn_80129D10(s32, s32);
GameWorldObject *fn_800A1FE0(GameEntity *, GameVec3 *);
GameWorldObject *fn_800A2080(GameEntity *, GameVec3 *);
s32 fn_800A1DF8(GameEntity *, GameWorldObject *, s32);
s32 fn_800DD9A0(GameEntity *, const void *);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* State 0 of state92 calls fn_800A1FE0 (state91 set) or fn_800A2080 and keeps the result in objectFE0. State 1
   sets bit 31 of flags7A8 when fn_800A1DF8 returns nonzero (state91 set) or valueA4 has counted up to 9; while
   it counts, the hit table is applied as long as value796 is 0. */
void fn_80099354(GameEntity *e)
{
    HitTable table = {
        -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 30.0f, 0.0f, 0.0f }, 1, 2, { 0xA, 0, 0, 0 }, 0
    };
    GameVec3 offset;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x9004;
        offset.x = 0.0f;
        offset.y = 30.0f;
        offset.z = 0.0f;
        if (e->state91 != 0) {
            object = fn_800A1FE0(e, &offset);
            fn_80129D10(0, 0xB3);
        } else {
            object = fn_800A2080(e, &offset);
            fn_80129D10(0, 0x70);
        }
        if (object == NULL) {
            e->flags7A8 |= 0x80000000;
        }
        e->objectFE0 = object;
        e->value78 = 1.0f;
        e->value7C = 1.0f;
        e->scale80 = 1.0f;
        e->valueA4 = 0.0f;
        e->value796 = 0;
        *((Entity304 *)e)->flags304 &= ~0x4000000;
        e->state92++;
        break;
    case 1:
        if (e->state91 != 0) {
            if (fn_800A1DF8(e, e->objectFE0, 1) != 0) {
                e->objectFE0 = NULL;
                e->flags7A8 |= 0x80000000;
            }
        } else {
            e->valueA4 += step;
            if (e->valueA4 < 9.0f) {
                if (e->value796 == 0) {
                    table.scale.x = 70.0f;
                    fn_800DD9A0(e, &table);
                    fn_800FE970(player, e, 0, NULL, table.scale.x, 0x22800, 10);
                }
            } else {
                e->flags7A8 |= 0x80000000;
            }
        }
        break;
    }
}
