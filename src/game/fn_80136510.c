#include "game.h"

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x94 - 0x6C];
    u8 kind94;
    u8 pad95[0x184 - 0x95];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x2C4 - 0x198];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7E8 - 0x7AC];
    u32 flags7E8;
    u8 pad7EC[0xA88 - 0x7EC];
} Actor;

typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92;
    u8 state93;
} Scene;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    Actor *actor0;
    u8 pad4[4];
    Actor *actors8; /* 0xA88-byte entries, count at 0x3C */
    u8 padC[0x3C - 0xC];
    u32 count3C;
    u8 pad40[0x52488 - 0x40];
    void *object52488;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
Actor *fn_8009F844(s32);
void fn_8009FC30(s32 id, u32 mask, s32 set);
void fn_8009FC80(void);
void fn_800E0744(s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
s32 fn_8012A2E8(s32, s32, s32);
s32 fn_8012A32C(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_80136998(Scene *);
void fn_80136CD0(Scene *);
void fn_80136DBC(Scene *);
void fn_80136F28(Scene *);
void fn_80137668(Scene *);
void fn_801377D4(Scene *);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_8018B500(s32, s32, s32);
void fn_8019C7CC(void *);
void fn_8019CAC0(void *);
void fn_8019CF9C(void *);

/* A scene's state machine on state91, 0 to 5: state 2 calls fn_80136998, fn_80136F28, fn_80136CD0 and fn_80136DBC
   until fn_8018AC50 returns true, state 3 places or creates the entity with id 6 and hands the actors of kind 0x87
   and 0x88 to fn_8019C7CC, and state 5 hands the scene to fn_8019CF9C. */
void fn_80136510(Scene *scene) {
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *actor;
    Actor *other;

    switch (scene->state91) {
    case 0:
        scene->state91++;
        lbl_803381B0->flagsA8C |= 0x0A000000;
        fn_8009FC30(0, 6, 0);
        player->angle2EC = 0.0f;
        player->angle194 = 0.0f;
        fn_8009F65C(1);
        fn_8012A2E8(0, 600, 0);
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA98 |= 0x1000;
        fn_8012A368(0x35);
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 0xA);
        } else {
            fn_800F93A4(player, 0, 0, 0, 0xA);
        }
        break;
    case 1:
        fn_801377D4(scene);
        fn_80137668(scene);
        break;
    case 2:
        if (fn_8018AC50(scene, NULL, NULL)) {
            scene->state91 = 3;
            break;
        }
        switch (scene->state93) {
        case 0:
            if (fn_8012A32C(0)) {
                fn_8012A1C0(0);
                scene->state93++;
            }
            break;
        case 1:
            if (fn_8012A200(0)) {
                fn_8012A0E4(0, 9);
                scene->state93++;
            }
            break;
        }
        fn_80136998(scene);
        fn_80136F28(scene);
        fn_80136CD0(scene);
        fn_80136DBC(scene);
        break;
    case 3:
        fn_8009FC80();
        fn_8019CAC0(GAME_WORDS->object52488);
        actor = fn_8009F844(6);
        if (actor != NULL) {
            actor->position184.y = actor->referenceY;
        }
        lbl_803381B0->flagsC5C |= 0x40000000;
        player->flags2C4 &= ~0x40000;
        GAME_WORDS->actor0->flags2C4 &= ~0x40000;
        lbl_803381B0->flagsA98 &= ~0x1000;
        actor = fn_8009F844(6);
        if (actor != NULL) {
            actor->flags7A8 &= ~0x20;
            actor->flags2C4 &= ~0x40000;
            fn_800FE8C0(actor, 1, 0);
            actor->position60.y = 120.0f;
            actor->position60.z = 7620.0f;
        } else {
            if (fn_8009F844(0x1D) == NULL) {
                fn_8009F3C4(-1, 0x1036B707, 0x1D, 0, 0, 0.0f, 0.0f, -39.5f, 7620.0f, 0x202, 0xFF, 0);
            }
            other = fn_8009F844(0x1D);
            if (other != NULL) {
                other->flags7E8 &= ~0x80000000;
                other->position184.y = -39.5f;
                actor = fn_8009F3C4(-1, 0x6B707, 6, 1, 0, 3.1415927f, 0.0f, 130.0f, other->position184.z,
                                    0x100201, 0xFF, 0);
            }
        }
        if (actor != NULL && actor->kind94 == 6) {
            fn_800FE8C0(actor, 1, 8);
        }
        for (actor = GAME_WORDS->actors8; actor < GAME_WORDS->actors8 + GAME_WORDS->count3C; actor++) {
            if (actor->kind94 == 0x87 || actor->kind94 == 0x88) {
                fn_8019C7CC(actor);
            }
        }
        fn_8009FC30(0, 6, 1);
        scene->state91++;
        lbl_803381B0->flagsA8C &= ~0x02000000;
        fn_8018B500(0x1C, 3, 1);
        fn_800E0744(0);
        if (scene->state93 <= 1) {
            fn_8012A1C0(0);
        }
        fn_8012A478();
        fn_8018A744(scene, 0);
        break;
    case 4:
        if (fn_8012A4B0()) {
            if (scene->state93 <= 1) {
                if (!fn_8012A200(0)) {
                    break;
                }
                fn_8012A0E4(0, 9);
            }
            scene->state91++;
        }
        break;
    case 5:
        fn_8019CF9C(scene);
        break;
    }
}
