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

/* Knocked into the air: arc, land, a random wait, then get up */
void fn_8002C488(GameEntity* entity) {
    int step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    u8 state = step;

    switch (state) {
    case 0:
        fn_800A42C4(entity, 0xB, 0xA, 0x10, 0);
        fn_80129E1C(entity, (fn_8019D630() & 3) + 0xE, 0);
        entity->state830 = state;
        if (++entity->countFB4 > 1) {
            entity->countFB4 = state;
            fn_800FE8C0(entity, 1, 0xB);
            return;
        }
        entity->value7EC = 15.6f;
        entity->speed7F0 = -0.2f;
        entity->state7E7 = 2;
        entity->flags7E8 = 0x80000100;
        entity->state92++;
        break;
    case 1:
        if (entity->value7EC <= frame * 2.0f) {
            entity->state92 = step + 1;
        }
        fn_800E36CC(entity);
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
            fn_80129E1C(entity, 0x31, 1);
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
    fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
}
