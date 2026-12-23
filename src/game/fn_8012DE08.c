/* A stage script's steps, keyed on state92: it spawns three objects (kept at 0xD8..0xE0) and an
   actor of type 6, lowers that actor to its referenceY and counts alpha277 of the type 0x87/0x88
   objects up and later down. On every call it also turns the three objects to the angle between
   the two work-area positions and sets the translation matrix at 0x27C of each. */
#include "game.h"

typedef struct Actor {
    GameTransform transform;
    f32 value78;
    f32 value7C;
    f32 scale80;
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 type94;
    u8 pad95[0xA4 - 0x95];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x178 - 0xAC];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x277 - 0x19C];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    GameMatrix matrix27C;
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
} Actor;

/* The script controller's own fields. */
typedef struct Script {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    s16 toggleA2;
    u8 padA4[0xCC - 0xA4];
    u8 stateCC;
    u8 padCD[0xD8 - 0xCD];
    Actor *objD8;
    Actor *objDC;
    Actor *objE0;
    u8 padE4[0x198 - 0xE4];
    s32 handle198;
} Script;

/* The fields of the main work area this file touches. */
typedef struct Work {
    Actor *actor0;
    u8 pad4[0xA70 - 4];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xC84 - 0xA84];
    Actor *listC84;
    u8 padC88[0x19E8 - 0xC88];
    GameVec3 position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;
} Work;

#define WORK ((Work *)lbl_803381B0)

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F844(s32);
s32 fn_800A42C4(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
void PSMTXTrans(GameMatrix, f32, f32, f32);

void fn_8012DE08(Script *script)
{
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *obj = NULL;
    Actor *actor = NULL;
    GameVec3 out;
    GameVec3 pos;

    switch (script->state92) {
    case 0:
        script->handle198 = fn_800E28FC(0x4000000, 0, 0xFF, 0x3C, 0);
        player->flags2C4 |= 0x40000;
        WORK->actor0->flags2C4 |= 0x40000;
        WORK->flagsA70 |= 0x20;
        script->state92++;
        break;
    case 1:
        if (fn_800E2A20(script->handle198)) {
            fn_800E2A5C(script->handle198);
            player->flags2C4 &= ~0x40000;
            WORK->actor0->flags2C4 &= ~0x40000;
            WORK->flagsA70 &= ~0x20;
            WORK->flagsA80 |= 0x8000;
            script->state92++;
        }
        break;
    case 2:
        pos = player->position184;
        pos.y += 400.0f;
        pos.z += 340.0f;
        fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
        obj = fn_800F47C8(-1, 7, 0x87, 0, 0xFF, 0.0f, out.x, out.y, out.z, 0x202, 0);
        script->objD8 = obj;
        if (obj != NULL) {
            obj->value78 = 1.0f;
            obj->scale80 = 1.0f;
            obj->flags8C |= 0x10;
            obj->alpha277 = 0;
        }
        fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
        obj = fn_800F47C8(-1, 7, 0x88, 0, 0xFF, 0.0f, out.x, out.y, out.z, 0x202, 0);
        script->objDC = obj;
        if (obj != NULL) {
            obj->value78 = 0.98f;
            obj->scale80 = 0.98f;
            obj->flags8C |= 0x10;
            obj->alpha277 = 0;
        }
        fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
        obj = fn_800F47C8(-1, 7, 0x88, 1, 0xFF, 0.0f, out.x, out.y, out.z, 0x202, 0);
        script->objE0 = obj;
        if (obj != NULL) {
            obj->value78 = 0.96f;
            obj->scale80 = 0.96f;
            obj->flags8C |= 0x10;
            obj->alpha277 = 0;
        }
        script->state92++;
        break;
    case 3:
        actor = fn_8009F3C4(-1, 0x6B707, 6, 0, 0xFF, -2.0943952f, 0.0f, 900.0f,
                            player->position184.z + 400.0f, 0x100201, 0xFF, 0);
        if (actor != NULL) {
            fn_800A42C4(actor, 0x80000004, 0, 1, 0);
            fn_800FE8C0(actor, 6, 0);
            actor->flags7A8 |= 0x20;
            script->state92++;
        }
        break;
    case 4:
        if (script->toggleA2 == 0) {
            script->toggleA2 = 1;
        } else {
            script->toggleA2 = 0;
        }
        if (script->toggleA2 == 0) {
            for (obj = WORK->listC84; obj != NULL; obj = obj->next784) {
                if (obj->type94 == 0x87 || obj->type94 == 0x88) {
                    if (!(obj->alpha277 & 0x80)) {
                        obj->alpha277++;
                    } else {
                        script->state92++;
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
                script->state92++;
            }
        }
        break;
    case 6:
        if (script->stateCC > 3) {
            for (obj = WORK->listC84; obj != NULL; obj = obj->next784) {
                if (obj->type94 == 0x87 || obj->type94 == 0x88) {
                    obj->flags2C4 |= 0x40000;
                }
            }
            script->handle198 = fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
            WORK->flagsA80 &= ~0x8000;
            script->state92++;
        }
        break;
    case 7:
        for (obj = WORK->listC84; obj != NULL; obj = obj->next784) {
            if (obj->type94 == 0x87 || obj->type94 == 0x88) {
                if (obj->alpha277 > 2) {
                    obj->alpha277 -= 2;
                } else {
                    script->state92++;
                }
            }
        }
        break;
    }

    obj = script->objD8;
    if (obj != NULL && obj->type94 == 0x87) {
        obj->transform.rotation.y = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
        obj->flags178 |= 0x10;
        obj->valueA4 += 0.01f;
        if (obj->valueA4 > 1.0f) {
            obj->valueA4 = 0.0f;
        }
        PSMTXTrans(obj->matrix27C, -obj->valueA4, -obj->valueA4, 1.0f);
    }
    obj = script->objDC;
    if (obj != NULL && obj->type94 == 0x88) {
        obj->transform.rotation.y = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
        obj->flags178 |= 0x10;
        obj->valueA4 += 0.005f;
        if (obj->valueA4 > 1.0f) {
            obj->valueA4 = 0.0f;
        }
        PSMTXTrans(obj->matrix27C, 0.0f, -obj->valueA4, 1.0f);
    }
    obj = script->objE0;
    if (obj != NULL && obj->type94 == 0x88) {
        obj->transform.rotation.y = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
        obj->flags178 |= 0x10;
        obj->valueA4 += 0.002f;
        if (obj->valueA4 > 1.0f) {
            obj->valueA4 = 0.0f;
        }
        obj->valueA8 += 0.001f;
        if (obj->valueA8 > 1.0f) {
            obj->valueA8 = 0.0f;
        }
        PSMTXTrans(obj->matrix27C, obj->valueA8, -obj->valueA4, 1.0f);
    }
}
