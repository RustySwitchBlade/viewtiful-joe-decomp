#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
GameEntity* fn_800A1DAC(int a, int type);
void fn_800A1B68(GameEntity* entity);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(GameEntity* entity, int sound, int b);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
u32 fn_8019D630(void);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns toward the partner, then charges up a joint effect linked to it */
void fn_8001CF60(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    GameEntity* other;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x11, 0, 1, 4);
        if (entity->state94 == 0xB3) {
            other = fn_800A1DAC(0, 0xE3);
        } else {
            other = fn_800A1DAC(0, 0x7D);
        }
        if (other != NULL) {
            if (other->transform.position.z > entity->transform.position.z) {
                entity->angle2EC = 0.0f;
            } else {
                entity->angle2EC = 3.1415927f;
            }
        }
        fn_800A1B68(entity);
        entity->flags7A8 &= ~0x100;
        entity->timer7DC = 0.0f;
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.09773844f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->value7EC = frame * 0.9f;
        break;
    case 2:
        fn_800E348C(entity, 0x12, 0, 1, 2);
        fn_80129E1C(entity, 0x44, 1);
        entity->flag7D0 = 1;
        entity->flags17C = (entity->flags17C | 0x100000) & ~0x80000;
        if (entity->state94 == 0xB3) {
            other = fn_800F47C8(0.0f, -1, 7, 0xE2, 0, 0xFF, 0.0f, 0.0f, 0.0f, 2, entity->group794);
        } else {
            other = fn_800F47C8(0.0f, -1, 7, 0x68, 0, 0xFF, 0.0f, 0.0f, 0.0f, 2, entity->group794);
        }
        if (other != NULL) {
            fn_800EA618((u8*)other + 0x250, entity, 9);
        }
        switch ((int)(fn_8019D630() & 3)) {
        case 0:
            fn_80129E1C(entity, 0x3B, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x3C, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x3D, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x3B, 1);
            break;
        }
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            if ((s16)lbl_803381B0->value52470 == 0) {
                lbl_803381B0->value1BC8 = 0.0f;
                lbl_803381B0->value1BBC = 0.0f;
                lbl_803381B0->flagsA78 &= ~0x800000;
            }
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.09773844f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->value7EC = frame * 0.9f;
        break;
    }
}
