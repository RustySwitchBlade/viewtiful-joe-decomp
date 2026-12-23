#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
f32 fn_80032DE0(GameEntity* entity);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Knocked backward: slide, fall, land, a random wait, then get up */
void fn_8002C7D4(GameEntity* entity) {
    int step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    u8 state = step;

    switch (state) {
    case 0:
        fn_800A42C4(entity, 0xB, 0, 0x11, 0);
        entity->state830 = state;
        entity->flags8C |= 0x8000;
        entity->flags7A8 &= ~0x10;
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            entity->countFB4 = entity->countFB4 + 1;
        } else {
            entity->countFB4 = entity->countFB4 + 2;
        }
        if (entity->countFB4 > 4) {
            entity->countFB4 = 0;
            fn_800FE8C0(entity, 1, 0xB);
            return;
        }
        entity->state92++;
    case 1:
        entity->value7EC = frame * 0.9f;
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
            entity->value7EC = frame * 1.8f;
        }
        break;
    case 2:
        if (entity->value7EC <= 0.0f) {
            entity->state92 = step + 1;
        }
        break;
    case 3:
        fn_800A42C4(entity, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            fn_800A42C4(entity, 0x38, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 4:
        if (fn_800E36CC(entity) != 0) {
            entity->timerAC = (int)(fn_8019D630() & 7);
            fn_800A42C4(entity, 0x3A, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 5:
        fn_800E36CC(entity);
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - frame, 2)) <= 0.0f) {
            fn_800A42C4(entity, 0x39, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 6:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->valueFAC <= 0) {
                fn_800FE8C0(entity, 3, 0);
            } else if (ABS(fn_80032DE0(entity)) < 200.0f) {
                fn_800FE8C0(entity, 1, 0xC);
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        }
        break;
    }
    entity->value7EC += frame * 1.4f;
    fn_800FE808(entity, entity->speed7F0 * frame, 3.1415927f - entity->transform.rotation.y);
}
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);

/* Knocked back away from target820 after repeated hits, then lands and gets up */
void fn_8002CB24(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x45, 0, 4, 1);
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            entity->countFB4 = entity->countFB4 + 1;
        } else {
            entity->countFB4 = entity->countFB4 + 2;
        }
        if (entity->countFB4 > 7) {
            entity->countFB4 = 0;
            entity->flags7A8 |= 0x70;
            fn_800FE8C0(entity, 1, 1);
            return;
        }
        if (entity->transform.position.z >= entity->target820.z) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
        entity->flags7E8 = 0x80000100;
        entity->value7EC = 13.0f;
        entity->speed7F0 = 0.0f;
        entity->state7E7 = 1;
        entity->value7B4 = -12.0f;
        fn_80129E1C(entity, (fn_8019D630() & 3) + 0xE, 0);
        entity->state92++;
    case 1:
        entity->value7EC += frame * 0.9f;
        if (fn_800E36CC(entity) == 0) {
            break;
        }
        goto next;
    case 2:
        fn_800A42C4(entity, 0x46, 0, 4, 1);
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if (!(entity->transform.position.y <= entity->referenceY) || entity->state7E7 != 0) {
            break;
        }
        goto next;
    case 4:
        fn_80129E1C(entity, 0x31, 1);
        fn_800A42C4(entity, 0x38, 0, 4, 1);
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->timerAC = (int)(fn_8019D630() & 7);
            entity->state92++;
        }
        break;
    case 6:
        fn_800E36CC(entity);
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - frame, 2)) <= 0.0f) {
            fn_800A42C4(entity, 0x39, 0, 0, 8);
            fn_80129E1C(entity, (fn_8019D630() & 3) + 0xE, 0);
        next:
            entity->state92++;
        }
        break;
    case 7:
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
    entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 1.2566371f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    if ((entity->value7B4 += frame * 0.2f) > 0.0f) {
        entity->value7B4 = 0.0f;
    }
    fn_800FE808(entity, entity->value7B4 * frame, entity->angle2EC);
}
