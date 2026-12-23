#include "game.h"

/* The entity fields this function uses. */
typedef struct Actor {
    GameTransform transform;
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
    GameVec3 vector190;
    u8 pad19C[0x277 - 0x19C];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    f32 matrix27C[3][4];
    u8 pad2AC[0x2C4 - 0x2AC];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x784 - 0x2D8];
    struct Actor *next784;
    u8 pad788[0x794 - 0x788];
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
} Actor;

/* The Game fields this function uses. */
typedef struct Work {
    Actor *actor0;
    u8 pad4[0xA70 - 4];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xA98 - 0xA84];
    u32 flagsA98;
    u8 padA9C[0xC84 - 0xA9C];
    Actor *listC84; /* linked through next784 */
    u8 padC88[0x19E8 - 0xC88];
    GameVec3 position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;
} Work;

typedef struct Scene {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    s16 toggleA2;
    u8 padA4[0xCC - 0xA4];
    u8 stepCC;
    u8 padCD[0xD8 - 0xCD];
    Actor *actorD8;
    Actor *actorDC;
    Actor *actorE0;
    u8 padE4[0x1A2 - 0xE4];
    s16 handle1A2;
} Scene;

#define WORK ((Work *)lbl_803381B0)

s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_8009FEC0(s32, s32, s32);
void fn_8009F65C(s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
Actor *fn_8009F844(s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_800A42C4(Actor *, u32, s32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);

/* Steps the scene through state92, then updates the angle and translation matrix of the actors it spawned in state 2. */
void fn_80136F28(Scene *scene)
{
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *actor = NULL; /* start value never read, nor is other's; the original clears both here too */
    Actor *other = NULL;

    switch (scene->state92) {
    case 0:
        scene->handle1A2 = fn_800E28FC(0x04000000, 0, 255, 60, 0);
        player->flags2C4 |= 0x40000;
        WORK->actor0->flags2C4 |= 0x40000;
        scene->state92++;
        break;
    case 1:
        if (fn_800E2A20(scene->handle1A2)) {
            fn_800E2A5C(scene->handle1A2);
            player->flags2C4 &= ~0x40000;
            WORK->actor0->flags2C4 &= ~0x40000;
            WORK->flagsA70 |= 0x20;
            WORK->flagsA98 &= ~0x1000;
            WORK->flagsA80 |= 0x8000;
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(0x88, 4, 6);
            fn_8009F65C(1);
            scene->state92++;
        }
        break;
    case 2: {
        GameVec3 out;
        GameVec3 position = player->position184;

        position.y += 400.0f;
        position.z += 340.0f;
        fn_800067D0(player->group794, 0x80000, &position, &player->vector190, NULL, &out, NULL, 0);
        actor = fn_800F47C8(-1, 7, 0x87, 0, 0, 0.0f, out.x, out.y, out.z, 0x202, 0);
        scene->actorD8 = actor;
        if (actor != NULL) {
            actor->alpha277 = 0;
            actor->flags8C |= 0x10;
            actor->value78 = 1.0f;
            actor->scale80 = 1.0f;
        }
        fn_800067D0(player->group794, 0x80000, &position, &player->vector190, NULL, &out, NULL, 0);
        actor = fn_800F47C8(-1, 7, 0x88, 0, 0, 0.0f, out.x, out.y, out.z, 0x202, 0);
        scene->actorDC = actor;
        if (actor != NULL) {
            actor->alpha277 = 0;
            actor->flags8C |= 0x10;
            actor->value78 = 0.98f;
            actor->scale80 = 0.98f;
        }
        fn_800067D0(player->group794, 0x80000, &position, &player->vector190, NULL, &out, NULL, 0);
        actor = fn_800F47C8(-1, 7, 0x88, 1, 0, 0.0f, out.x, out.y, out.z, 0x202, 0);
        scene->actorE0 = actor;
        if (actor != NULL) {
            actor->alpha277 = 0;
            actor->flags8C |= 0x10;
            actor->value78 = 0.96f;
            actor->scale80 = 0.96f;
        }
        scene->state92++;
        break;
    }
    case 3: {
        Actor *source = fn_8009F844(0x1D);

        if (source != NULL) {
            other = fn_8009F3C4(-1, 0x36B707, 6, 1, 0, -2.0943952f, 0.0f, 700.0f, source->position184.z, 0x100201,
                                255, 0);
            if (other != NULL) {
                fn_800A42C4(other, 0x80000004, 0, 1, 0);
                fn_800FE8C0(other, 6, 0);
                other->flags7A8 |= 0x20;
                scene->state92++;
            }
        }
        break;
    }
    case 4:
        if (scene->toggleA2 == 0) {
            scene->toggleA2 = 1;
        } else {
            scene->toggleA2 = 0;
        }
        if (scene->toggleA2 == 0) {
            for (actor = WORK->listC84; actor != NULL; actor = actor->next784) {
                if (actor->state94 == 0x87 || actor->state94 == 0x88) {
                    if (actor->alpha277 < 0x70) {
                        actor->alpha277++;
                    } else {
                        scene->state92++;
                        break;
                    }
                }
            }
        }
        /* fall through */
    case 5:
        other = fn_8009F844(6);
        if (other != NULL) {
            if (other->position184.y > other->referenceY) {
                other->position184.y -= 2.5f;
            } else {
                fn_800A42C4(other, 0x80000002, 0, 1, 15);
                scene->state92++;
            }
        }
        break;
    case 6:
        if (scene->stepCC > 2) {
            for (actor = WORK->listC84; actor != NULL; actor = actor->next784) {
                if (actor->state94 == 0x87 || actor->state94 == 0x88) {
                    actor->flags2C4 |= 0x40000;
                }
            }
            scene->handle1A2 = fn_800E28FC(0x14000000, 255, 0, 60, 0);
            WORK->flagsA80 &= ~0x8000;
            scene->state92++;
        }
        break;
    case 7:
        for (actor = WORK->listC84; actor != NULL; actor = actor->next784) {
            if (actor->state94 == 0x87 || actor->state94 == 0x88) {
                if (actor->alpha277 > 2) {
                    actor->alpha277 -= 2;
                } else {
                    scene->state92++;
                }
            }
        }
        break;
    case 8:
        break;
    }

    actor = scene->actorD8;
    if (actor != NULL && actor->state94 == 0x87) {
        actor->transform.rotation.y = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
        actor->flags178 |= 0x10;
        actor->valueA4 += 0.01f;
        if (actor->valueA4 > 1.0f) {
            actor->valueA4 = 0.0f;
        }
        PSMTXTrans(actor->matrix27C, -actor->valueA4, -actor->valueA4, 1.0f);
    }
    actor = scene->actorDC;
    if (actor != NULL && actor->state94 == 0x88) {
        actor->transform.rotation.y = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
        actor->flags178 |= 0x10;
        actor->valueA4 += 0.005f;
        if (actor->valueA4 > 1.0f) {
            actor->valueA4 = 0.0f;
        }
        PSMTXTrans(actor->matrix27C, 0.0f, -actor->valueA4, 1.0f);
    }
    actor = scene->actorE0;
    if (actor != NULL && actor->state94 == 0x88) {
        actor->transform.rotation.y = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
        actor->flags178 |= 0x10;
        actor->valueA4 += 0.002f;
        if (actor->valueA4 > 1.0f) {
            actor->valueA4 = 0.0f;
        }
        actor->valueA8 += 0.001f;
        if (actor->valueA8 > 1.0f) {
            actor->valueA8 = 0.0f;
        }
        PSMTXTrans(actor->matrix27C, actor->valueA8, -actor->valueA4, 1.0f);
    }
}
