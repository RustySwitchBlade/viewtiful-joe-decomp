#include "game.h"

/* The entity fields this function uses. */
typedef struct Actor {
    u8 pad0[0xD8];
    u16 flagsD8;
    u8 padDA[0x194 - 0xDA];
    f32 angle194;
    u8 pad198[0x19C - 0x198];
    GameVec3 position19C;
} Actor;

/* The script controller's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u8 pad9E[0xCC - 0x9E];
    u8 stepCC;
    u8 padCD;
    u8 stateCE;
} Script;

/* The fields of the main work area this function uses. */
typedef struct Work {
    u8 pad0[0x18];
    GameRecord2C *records18;
    u8 pad1C[0xA78 - 0x1C];
    u32 flagsA78;
    u8 padA7C[0x19E8 - 0xA7C];
    GameVec3 position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;
    u8 pad1AC4[0x1AF4 - 0x1AC4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    GameVec3 angles1B0C;
    u8 pad1B18[0x1B24 - 0x1B18];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 value1BFC;
    f32 value1C00;
} Work;

#define WORK ((Work *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
Actor *fn_8009F844(s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
f64 fn_801B527C(f64);

/* Steps the camera fields of the main work area through stateCE: placed around the player in state 0, moved a little
   on each call in state 1, placed around the actor of kind 6 in state 2; state 3 ends the step once stepCC is past 4.
   Every call stores fn_800E91BC of the two vectors at 0x1AB8 and 0x19E8 in the first of the records at 0x18. */
void fn_8012D8AC(Script *script)
{
    Actor *player = (Actor *)&lbl_802C6280;
    GameRecord2C *record = WORK->records18;
    Actor *actor;

    WORK->flagsA78 |= 0x08000000;
    WORK->value1BFC = 1.0f;
    WORK->value1C00 = 1.0f;

    switch (script->stateCE) {
    case 0:
        script->timer9C = 60;
        fn_800050EC(0, 0, 1);
        WORK->cameraTarget1AF4.x = player->position19C.x;
        WORK->cameraTarget1AF4.y = player->position19C.y + 150.0f;
        WORK->cameraTarget1AF4.z = player->position19C.z + 90.0f;
        WORK->cameraPos1B00.x = player->position19C.x;
        WORK->cameraPos1B00.y = player->position19C.y + 50.0f;
        WORK->cameraPos1B00.z = player->position19C.z;
        WORK->value1B24 = 250.0f;
        script->timer9C = 45;
        script->stateCE++;
        break;
    case 1: {
        Work *work;
        f64 z;

        WORK->value1BFC = 0.7f;
        if (player->angle194 < 0.6108653f) {
            player->angle194 += 0.008726646f;
        }
        work = WORK;
        work->angles1B0C.y -= 0.01012291f;
        script->timer9C++;
        z = work->cameraTarget1AF4.z;
        work->cameraTarget1AF4.z = z + fn_801B527C(script->timer9C * 0.58f * 3.1415927f / 180.0f) * 0.5;
        if (script->stepCC > 3) {
            script->stateCE++;
        }
        break;
    }
    case 2:
        actor = fn_8009F844(6);
        if (actor != NULL) {
            fn_800050EC(0, 0, 0);
            WORK->angles1B0C.x = 0.148353f;
            WORK->angles1B0C.y = -2.0943952f;
            WORK->angles1B0C.z = 0.0f;
            WORK->cameraTarget1AF4.x = actor->position19C.x;
            WORK->cameraTarget1AF4.y = actor->position19C.y + 80.0f;
            WORK->cameraTarget1AF4.z = actor->position19C.z;
            WORK->cameraPos1B00.x = actor->position19C.x;
            WORK->cameraPos1B00.y = actor->position19C.y + 60.0f;
            WORK->cameraPos1B00.z = actor->position19C.z;
            WORK->value1B24 = 200.0f;
            actor->angle194 = 3.1415927f;
            actor->flagsD8 |= 0x100;
            player->angle194 = 0.0f;
            script->timer9C = 120;
            script->stateCE++;
        }
        break;
    case 3:
        if (script->stepCC > 4) {
            fn_80005108(0, 1);
            script->state91++;
        }
        break;
    case 4: /* does nothing, but the comparison tree of the original has five cases */
        break;
    }
    record->value18 = fn_800E91BC(&WORK->position1AB8, &WORK->position19E8);
}
