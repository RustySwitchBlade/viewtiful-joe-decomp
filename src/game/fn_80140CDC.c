#include "game.h"

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x70];
    f32 value70;
    u8 pad74[0x78 - 0x74];
    f32 value78;
    u8 pad7C[0x80 - 0x7C];
    f32 scale80;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0xA4 - 0x95];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x178 - 0xAC];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 position19C;
    u8 pad1A8[0x277 - 0x1A8];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    f32 mtx27C[3][4];
    u8 pad2AC[0x2C4 - 0x2AC];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x784 - 0x2D8];
    struct Actor *next784;
    u8 pad788[0x794 - 0x788];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0xA14 - 0x7AC];
    u32 flagsA14;
} Actor;

typedef struct Scene {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    s16 toggleA2;
    u8 padA4[0xCC - 0xA4];
    u8 stateCC;
    u8 padCD[0xD8 - 0xCD];
    Actor *parts[3];
    u8 padE4[0x198 - 0xE4];
    s32 slot198; /* index fn_800E28FC returns */
} Scene;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    Actor *actor0;
    u8 pad4[0xC84 - 4];
    Actor *listC84; /* linked through next784 */
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void PSMTXTrans(void *, f32, f32, f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F844(s32);
void fn_8009FC80(void);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
s32 fn_800A42C4(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
Actor *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_800FE8C0(void *, s32, s32);

/* A scene's state machine on state92, 0 to 7: state 2 creates the three parts, state 3 an actor. Each call also
   advances the translation offsets of the parts that exist and writes them to their matrices. */
void fn_80140CDC(Scene *e) {
    GameVec3 out;
    GameVec3 pos;
    Actor *player = PLAYER;
    Actor *o = NULL; /* start value never read, nor is actor's; the original clears both here too */
    Actor *actor = NULL;

    switch (e->state92) {
    case 0:
        e->slot198 = fn_800E28FC(0x04000000, 0, 0xFF, 0x3C, 0);
        player->flags2C4 |= 0x40000;
        GAME_WORDS->actor0->flags2C4 |= 0x40000;
        e->state92++;
        break;
    case 1:
        if (fn_800E2A20(e->slot198)) {
            fn_800E2A5C(e->slot198);
            fn_8009FC80();
            fn_8009FEC0(0x88, 4, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(6, 3, 6);
            fn_800A0094(0xE, 6);
            player->flags2C4 &= ~0x40000;
            GAME_WORDS->actor0->flags2C4 &= ~0x40000;
            lbl_803381B0->flagsA80 |= 0x8000;
            e->state92++;
        }
        break;
    case 2:
        pos = player->position184;
        pos.y += 500.0f;
        pos.z += 340.0f;
        fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
        o = fn_800F47C8(-1, 7, 0x87, 0, 0xFF, 0x202, 0, 0.0f, out.x, out.y, out.z);
        e->parts[0] = o;
        if (o != NULL) {
            o->alpha277 = 0;
            o->flags8C |= 0x10;
            o->scale80 = o->value78 = 0.9f;
        }
        fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
        o = fn_800F47C8(-1, 7, 0x88, 0, 0xFF, 0x202, 0, 0.0f, out.x, out.y, out.z);
        e->parts[1] = o;
        if (o != NULL) {
            o->alpha277 = 0;
            o->flags8C |= 0x10;
            o->scale80 = o->value78 = 0.88f;
        }
        fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
        o = fn_800F47C8(-1, 7, 0x88, 1, 0xFF, 0x202, 0, 0.0f, out.x, out.y, out.z);
        e->parts[2] = o;
        if (o != NULL) {
            o->alpha277 = 0;
            o->flags8C |= 0x10;
            o->scale80 = o->value78 = 0.86f;
        }
        e->state92++;
        break;
    case 3:
        actor = fn_8009F3C4(-1, 0x6B707, 6, 2, 0xFF, -2.0943952f, 0.0f, 900.0f,
                            player->position184.z + 500.0f, 0x100201, 0xFF, 0);
        if (actor != NULL) {
            fn_800A42C4(actor, 0x80000004, 0, 1, 0);
            fn_800FE8C0(actor, 6, 0);
            actor->flags7A8 |= 0x20;
            e->state92++;
        }
        break;
    case 4:
        if (e->toggleA2 == 0) {
            e->toggleA2 = 1;
        } else {
            e->toggleA2 = 0;
        }
        if (e->toggleA2 == 0) {
            for (o = GAME_WORDS->listC84; o != NULL; o = o->next784) {
                if (o->state94 == 0x87 || o->state94 == 0x88) {
                    if (!(o->alpha277 & 0x80)) {
                        o->alpha277++;
                    } else {
                        e->state92++;
                        break;
                    }
                }
            }
        }
        /* fall through */
    case 5:
        actor = fn_8009F844(6);
        if (actor != NULL) {
            if (actor->position184.y > actor->referenceY) {
                actor->position184.y -= 2.5f;
            } else {
                fn_800A42C4(actor, 0x80000002, 0, 1, 0xF);
                e->state92++;
            }
        }
        break;
    case 6:
        if (e->stateCC > 3) {
            for (o = GAME_WORDS->listC84; o != NULL; o = o->next784) {
                if (o->state94 == 0x87 || o->state94 == 0x88) {
                    o->flags2C4 |= 0x40000;
                }
            }
            e->slot198 = fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
            actor = fn_8009F844(6);
            if (actor != NULL) {
                actor->flagsA14 |= 0x10000;
            }
            fn_8009FC80();
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x26, 4, 6);
            lbl_803381B0->flagsA80 &= ~0x8000;
            e->state92++;
        }
        break;
    case 7:
        for (o = GAME_WORDS->listC84; o != NULL; o = o->next784) {
            if (o->state94 == 0x87 || o->state94 == 0x88) {
                if (o->alpha277 > 2) {
                    o->alpha277 -= 2;
                } else {
                    e->state92++;
                }
            }
        }
        break;
    }

    o = e->parts[0];
    if (o != NULL && o->state94 == 0x87) {
        o->value70 = fn_800E91BC(&o->position19C, &lbl_803381B0->position19E8);
        o->flags178 |= 0x10;
        o->valueA4 += 0.01f;
        if (o->valueA4 > 1.0f) {
            o->valueA4 = 0.0f;
        }
        PSMTXTrans(o->mtx27C, -o->valueA4, -o->valueA4, 1.0f);
    }
    o = e->parts[1];
    if (o != NULL && o->state94 == 0x88) {
        o->value70 = fn_800E91BC(&o->position19C, &lbl_803381B0->position19E8);
        o->flags178 |= 0x10;
        o->valueA4 += 0.005f;
        if (o->valueA4 > 1.0f) {
            o->valueA4 = 0.0f;
        }
        PSMTXTrans(o->mtx27C, 0.0f, -o->valueA4, 1.0f);
    }
    o = e->parts[2];
    if (o != NULL && o->state94 == 0x88) {
        o->value70 = fn_800E91BC(&o->position19C, &lbl_803381B0->position19E8);
        o->flags178 |= 0x10;
        o->valueA4 += 0.002f;
        if (o->valueA4 > 1.0f) {
            o->valueA4 = 0.0f;
        }
        o->valueA8 += 0.001f;
        if (o->valueA8 > 1.0f) {
            o->valueA8 = 0.0f;
        }
        PSMTXTrans(o->mtx27C, o->valueA8, -o->valueA4, 1.0f);
    }
}
