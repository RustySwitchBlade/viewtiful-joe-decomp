#include "game.h"
#include "game_entity.h"

extern u8 lbl_802152F8[];
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
f32 fn_8019D704(void);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_8009F3C4(f32 rot, int a, int type, int b, int c, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800DD9A0(GameEntity* entity, const void* table);
u32 fn_8019D630(void);

/* Summons twelve type-0x76 helpers in a band behind the screen, then shakes the camera */
void fn_80025894(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0xF, 0, 0, 4);
        fn_80129E1C(entity, 0xA, 0);
        fn_80129E1C(entity, 0x15, 0);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7CC = 0.0f;
        entity->state830 = 0xF0;
        entity->value796 = 0;
        entity->state92++;
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 0, 0xFF, 0.0f, 1100.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 0, 0xFF, 0.0f, 1000.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 0, 0xFF, 0.0f, 1150.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 1, 0xFF, 0.0f, 1100.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 1, 0xFF, 0.0f, 1000.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 1, 0xFF, 0.0f, 1150.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 2, 0xFF, 0.0f, 1100.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 2, 0xFF, 0.0f, 1000.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 2, 0xFF, 0.0f, 1150.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 3, 0xFF, 0.0f, 1100.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 3, 0xFF, 0.0f, 1000.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        fn_8009F3C4(0.0f, -1, 0x6B707, 0x76, 3, 0xFF, 0.0f, 1150.0f, fn_8019D704() * 60.000004f + 2427.0f,
                    2, 0xFF, entity->group794);
        lbl_803381B0->value1BC8 = 500.0f;
        lbl_803381B0->value1BBC = -0.3f;
        lbl_803381B0->flagsA78 |= 0x800000;
        entity->value7C4 = 360.0f;
    case 1:
        entity->value7EC = frame * 1.8f;
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            fn_800FE8C0(entity, 1, 0);
        } else {
            fn_800DD9A0(entity, lbl_802152F8);
        }
        if (entity->valueF4 == 110.0f) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0:
                fn_80129E1C(entity, 0xB, 0);
                break;
            case 1:
                fn_80129E1C(entity, 0x1C, 0);
                break;
            case 2:
                fn_80129E1C(entity, 0x1D, 0);
                break;
            case 3:
                fn_80129E1C(entity, 0x1E, 0);
                break;
            }
        }
        break;
    }
}
