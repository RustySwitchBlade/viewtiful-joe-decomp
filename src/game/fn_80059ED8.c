#include "game.h"
#include "game_entity.h"
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_800E36CC(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_8005D564(GameEntity *, int, int);
s32 fn_8005B5F8(GameEntity *, int);

void fn_80059ED8(GameEntity *entity, f32 delay) {
    register f32 dt __asm__("fr31") = lbl_803381B0->value52484;
    register u16 index __asm__("r0") = *(u16 *)((u8 *)entity + 0x98);
    register s32 direction __asm__("r30") = (index & 3) << 2;
    GameEntity *target = &lbl_802C6280;
    f32 angle;
    f32 elapsed;
    f32 limit;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position,
        (GameVec3 *)((u8 *)target + 0x60), entity->transform.rotation.y, dt * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (*(u8 *)((u8 *)entity + 0x93)) {
    case 0:
        fn_800E348C(entity, 0x7A, direction, 1, 6);
        fn_8005D564(entity, 0, 0);
        (*(u8 *)((u8 *)entity + 0x93))++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, 2.0f * dt, entity->transform.rotation.y);
        if (fn_8005B5F8(entity, 0) == 0) {
            elapsed = *(u8 *)((u8 *)entity + 0x1042) * 100.0f + 400.0f;
            limit = elapsed;
            if (delay <= limit) {
                fn_800FE8D8(entity, 1, 1, 1, 0);
            }
        }
        break;
    }
}
