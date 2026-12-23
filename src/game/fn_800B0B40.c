#include "game.h"
#include "game_entity.h"

/* Data passed to fn_800DD9A0; only the two fields cleared here are named. */
typedef struct EntityTable {
    u8 pad0[8];
    f32 value8;
    f32 valueC;
} EntityTable;

extern EntityTable lbl_8021E564;
extern GameEntity lbl_802C6280;

void fn_8002DBE0(GameEntity *entity, int a, int b);
f32 fn_80032E28(GameEntity *entity);
void fn_8003B2D8(GameEntity *entity, int type);
int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_800B10A8(GameEntity *entity, int a);
void fn_800B32FC(GameEntity *entity, void (*callback)(GameEntity *, int), u16 duration, u32 limit);
void fn_800B33B8(GameEntity *entity);
void fn_800DD9A0(GameEntity *entity, const void *table);
int fn_800E36CC(GameEntity *entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE8C0(GameEntity *entity, int a, int b);
int fn_80129E1C(GameEntity *entity, int sound, int b);

/* State handler, stepped by state92: 0 copies the player's position to 0x7AC, with the player's
   referenceY as its y, 1 turns the entity towards angle2EC until flag 0x10000 of flags174 is set,
   2 waits for the same flag,
   counts index9C0 down and calls fn_800FE8C0 with 0x26 when it runs out, otherwise with 0x1C. */
void fn_800B0B40(GameEntity *entity)
{
    f32 frame = lbl_803381B0->value52484;

    entity->valueA4 += frame;
    switch (entity->state92) {
    case 0:
        fn_800B32FC(entity, fn_8003B2D8, 1000, 0);
        entity->state7E7 = 1;
        entity->value2E8 = 10000.0f;
        entity->flags7A8 |= 0x20;
        fn_8002DBE0(entity, 0, 2);
        fn_800A42C4(entity, 0x80000001, 0, 0, 3);
        fn_80129E1C(entity, 0x15, 0);
        fn_800B10A8(entity, 1);
        *(GameVec3 *)&entity->value7AC = lbl_802C6280.transform.position;
        entity->angle7B0 = lbl_802C6280.referenceY;
        entity->state92++;
        break;
    case 1:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            lbl_8021E564.value8 = 0.0f;
            lbl_8021E564.valueC = 0.0f;
            fn_800DD9A0(entity, &lbl_8021E564);
            fn_800B10A8(entity, 2);
            fn_80129E1C(entity, 0x3F, 0);
            fn_8002DBE0(entity, 0, 0);
            fn_800A42C4(entity, 0x80000002, 0, 0, 3);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (entity->valueA4 > 3.0f) {
            entity->mode9B4 &= ~4;
        }
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            if (--entity->index9C0 <= 0) {
                fn_800B33B8(entity);
                fn_800FE8C0(entity, 1, 0x26);
            } else {
                fn_800FE8C0(entity, 1, 0x1C);
            }
        }
        break;
    }
}
