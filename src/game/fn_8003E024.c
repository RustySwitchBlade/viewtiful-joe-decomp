#include "game.h"
#include "game_entity.h"

/* The entity's animation block at 0xCC */
typedef struct AnimState {
    u8 pad0[0x28];
    f32 frame28;
} AnimState;

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8003B2D8(GameEntity* entity, int type);
void fn_8003629C(GameEntity* entity, void (*callback)(GameEntity* entity, int type), u16 value, int b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E36CC(void* object);
GameEntity* fn_800F47C8(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 group);
f32 fn_8019D704(void);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8003BCFC(GameEntity* entity);
f32 sinf(f32 x);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns to angle2EC and, on animation frame 125, spawns a row of five 0x40007 entities along z, 200 apart. Then spawns
 * one 0x6B707 entity (unless flagsAAC says it's done), moves x out to 200 while y bobs on a sine, and waits 78 */
void fn_8003E024(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    AnimState* anim = (AnimState*)((u8*)entity + 0xCC);
    f32 step = lbl_803381B0->value52484;
    f32 z;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x8000000C, 0, 0, 4);
        fn_80129E1C(entity, 7, 0);
        entity->state830 = 0xF0;
        fn_8003629C(entity, fn_8003B2D8, 1000, 0);
        entity->flag7D0 = 0;
        entity->timerB0 = 0.0f;
        entity->angle2EC = 0.0f;
        entity->state92++;
    case 1:
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(entity) != 0) {
            if (entity->value7D1 & 1) {
                fn_800FE8C0(entity, 1, 3);
            } else {
                entity->state92++;
            }
        }
        if (anim->frame28 == 125.0f) {
            fn_800F47C8(-1, 0x40007, 0x96, 0, 0.0f, 0xFF, 0.0f, 0.0f, player->transform.position.z - 500.0f + 0.0f,
                        0x202, 0);
            fn_800F47C8(-1, 0x40007, 0x96, 0, 0.0f, 0xFF, 0.0f, 0.0f, player->transform.position.z - 500.0f + 200.0f,
                        0x202, 0);
            fn_800F47C8(-1, 0x40007, 0x96, 0, 0.0f, 0xFF, 0.0f, 0.0f, player->transform.position.z - 500.0f + 400.0f,
                        0x202, 0);
            fn_800F47C8(-1, 0x40007, 0x96, 0, 0.0f, 0xFF, 0.0f, 0.0f, player->transform.position.z - 500.0f + 600.0f,
                        0x202, 0);
            fn_800F47C8(-1, 0x40007, 0x96, 0, 0.0f, 0xFF, 0.0f, 0.0f, player->transform.position.z - 500.0f + 800.0f,
                        0x202, 0);
            fn_80129E1C(entity, 0x22, 0);
            fn_80129E1C(entity, 0x23, 0);
        }
        break;
    case 2:
        if (!(lbl_803381B0->flagsAAC & 0x20000000)) {
            z = fn_8019D704() * 60.0f;
            if (z <= 0.0f) {
                z -= 90.0f;
            } else {
                z += 90.0f;
            }
            if (++entity->value7D3 > 4) {
                fn_8009F3C4(-1, 0x6B707, 0xDD, 0, 0.0f, 0xFF, 0.0f, -110.0f, z + 3000.0f, 0x202, 0, 0);
                entity->value7D3 = 0;
            } else {
                fn_8009F3C4(-1, 0x6B707, 0xDD, 0, 0.0f, 0xFF, 0.0f, -110.0f, z + 3000.0f, 0x202, 0xFF, 0);
            }
        }
        lbl_803381B0->flagsAAC |= 0x20000000;
        entity->state830 = 0;
        fn_8003BCFC(entity);
        entity->timerAC = 0.0f;
        entity->state92++;
    case 3:
        if ((entity->transform.position.x += 10.0f) >= 200.0f) {
            entity->transform.position.x = 200.0f;
        }
        entity->angle7B0 += step * 0.4f;
        while (entity->angle7B0 >= 3.1415927f) {
            entity->angle7B0 -= 6.2831855f;
        }
        while (entity->angle7B0 <= -3.1415927f) {
            entity->angle7B0 += 6.2831855f;
        }
        entity->transform.position.y += sinf(entity->angle7B0) * 1.1f;
        if (entity->transform.position.x >= 200.0f) {
            entity->timerAC = 0.0f;
            entity->state92++;
        }
        break;
    case 4:
        if ((entity->timerAC += step) >= 78.0f) {
            fn_800FE8C0(entity, 1, 4);
        }
        break;
    }
}
