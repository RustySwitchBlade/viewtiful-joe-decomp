#include "game.h"
#include "game_entity.h"

f32 fn_8019D6A4(void);
u32 fn_8019D630(void);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

/* Combo response: picks a counter after a long combo, else staggers toward the player */
void fn_8003AF60(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    f32 r = fn_8019D6A4();

    switch (entity->state92) {
    case 0:
        if (entity->count9BC > 2) {
            if (r < 0.25f) {
                entity->flagsA14 |= 0x02200000;
            } else if (r < 0.5f) {
                entity->flagsA14 |= 0x01200000;
            } else if (r < 0.75f) {
                entity->flagsA14 |= 0x00800000;
            } else if (r <= 1.0f) {
                entity->flagsA14 |= 0x00400000;
            }
            fn_800FE8C0(entity, 1, 0xE);
            break;
        }
        entity->countFB4 += 100;
        if (entity->countFB4 > 399) {
            fn_800FE8C0(entity, 1, 7);
            break;
        }
        if (entity->countFB4 > 199) {
            fn_800FE8C0(entity, 1, 2);
            break;
        }
        entity->valueA4 = 0.0f;
        fn_800A42C4(entity, entity->state94 == 6 ? 0x80000003 : 0x80000007, 0, 0, 2);
        if (entity->state94 == 6) {
            if ((u8)(fn_8019D630() % 3) == 0) {
                fn_80129E1C(entity, 0x1E, 1);
            }
        } else if (!(fn_8019D630() & 3)) {
            u8 voice = fn_8019D630() % 3;
            if (voice == 0) {
                fn_80129E1C(entity, 0x10, 1);
            } else if (voice == 1) {
                fn_80129E1C(entity, 0x11, 1);
            } else if (voice == 2) {
                fn_80129E1C(entity, 0x12, 1);
            }
        }
        entity->flags7A8 |= 0x20;
        entity->timerAC = 30.0f;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->value7EC = frame * 1.8f;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->timerAC -= frame) < 0.0f) {
            if (entity->flagsA14 & 0x80000) {
                fn_800FE8D8(entity, 1, 5, 1, 0);
                entity->mode9BA = 0;
            } else {
                entity->flags7A8 &= ~0x20;
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}

/*
 * Nothing references this constant. It is probably the pool of a function between here and
 * fn_8003B2D8 that the original linker stripped; the placeholder keeps the .rodata layout.
 */
const f32 lbl_801F92BC __attribute__((section(".rodata"))) = 40000.0f;
