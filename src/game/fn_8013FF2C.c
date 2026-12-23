#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u16 timer9E;
    u8 padA0[0xCC - 0xA0];
    u8 stateCC;
    u8 stateCD;
    u8 stateCE;
    u8 padCF[0x1A2 - 0xCF];
    s16 value1A2;
} Ctl;

/* The entity fields these functions touch, by offset. */
typedef struct {
    u8 pad0[0xD8];
    u16 flagsD8;
    u8 padDA[0x104 - 0xDA];
    f32 value104;
    u8 pad108[0x17C - 0x108];
    u32 flags17C;
    u8 pad180[0x184 - 0x180];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 position19C;
    u8 pad1A8[0x2C4 - 0x1A8];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7EC - 0x7AC];
    f32 value7EC;
} Actor;

/* The records of the work area's list at 0x8. */
typedef struct {
    u8 pad0[0x94];
    u8 kind94;
    u8 pad95[0xA88 - 0x95];
} Object8;

/* The fields of the main work area (lbl_803381B0) used here. */
typedef struct {
    Actor *actor0;
    u8 pad4[0x8 - 0x4];
    Object8 *objects8;
    u8 padC[0x18 - 0xC];
    GameRecord2C *records18;
    u8 pad1C[0x3C - 0x1C];
    s32 objectCount3C;
    u8 pad40[0x118 - 0x40];
    u32 flags118;
    u8 pad11C[0xA70 - 0x11C];
    u32 flagsA70;
    u8 padA74[0xA78 - 0xA74];
    u32 flagsA78;
    u8 padA7C[0xA8C - 0xA7C];
    u32 flagsA8C;
    u8 padA90[0xA98 - 0xA90];
    u32 flagsA98;
    u8 padA9C[0xAC0 - 0xA9C];
    u32 flagsAC0;
    u8 padAC4[0xC5C - 0xAC4];
    u32 flagsC5C;
    u8 padC60[0x19E8 - 0xC60];
    GameVec3 eye19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 at1AB8;
    u8 pad1AC4[0x1AF4 - 0x1AC4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    GameVec3 baseRotation1B0C;
    u8 pad1B18[0x1B24 - 0x1B18];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 time1BFC;
    f32 value1C00;
    u8 pad1C04[0x52488 - 0x1C04];
    void *object52488;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
void *fn_8009F844(s32);
void fn_8009FC80(void);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_800FC5E0(s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
s32 fn_8012A2E8(s32, s32, s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_80140338(Ctl *);
void fn_8014066C(Ctl *);
void fn_80140758(void *);
void fn_80140CDC(void *);
void fn_8018A744(void *, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_8018B500(s32, s32, s32);
void fn_8019C7CC(void *);
void fn_8019CAC0(void *);
void fn_8019CF9C(void *);
f64 fn_801B527C(f64);

/* A controller's state machine on state91, 0 to 6. State 3 calls fn_80140338, fn_80140CDC, fn_8014066C and
   fn_80140758 until fn_8018AC50 returns nonzero; state 4 then changes the flags of the player, of the actor
   fn_8009F844(6) returns and of the work area, and calls fn_8019C7CC for the list's objects of kinds 0x87 and 0x88. */
void fn_8013FF2C(Ctl *e) {
    Actor *player = PLAYER;
    Actor *actor;
    Object8 *object;

    switch (e->state91) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        e->state91++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 0, 10);
            player->rotation190.y = player->angle2EC = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        if (fn_8012A4B0()) {
            e->state91++;
            fn_8012A368(0x16);
            fn_8009F65C(1);
            fn_800FC5E0(1);
            player->angle2EC = player->rotation190.y = 0.0f;
            GAME->flagsA8C |= 0x2000000;
            GAME->flagsA70 |= 0x8000000;
            fn_800FE8C0(player, 6, 0);
            fn_8012A2E8(0, 0x4B0, 0);
        }
        break;
    case 3:
        if (fn_8018AC50(e, NULL, NULL)) {
            e->state91 = 4;
        } else {
            fn_80140338(e);
            fn_80140CDC(e);
            fn_8014066C(e);
            fn_80140758(e);
        }
        break;
    case 4:
        fn_8019CAC0(GAME->object52488);
        actor = fn_8009F844(6);
        if (actor != NULL) {
            actor->position184.y = actor->referenceY;
        }
        GAME->flagsC5C |= 0x20000000;
        GAME->flagsA98 &= ~0x100;
        fn_800FE8C0(player, 1, 0);
        actor = fn_8009F844(6);
        if (actor != NULL) {
            /* flags2C4 is cleared twice as a matching aid: it gives the original order of the stores */
            actor->flags2C4 &= ~0x40000;
            actor->flags17C &= ~0x800000;
            actor->flags17C |= 0x1400000;
            actor->flags17C &= ~0x200000;
            actor->flags7A8 &= ~0x20;
            actor->flags2C4 &= ~0x40000;
            fn_800FE8C0(actor, 1, 0);
            actor->position184.z = 8000.0f;
            actor->rotation190.y = 0.0f;
        } else {
            fn_8009F3C4(-1, 0x6B707, 6, 2, 0xFF, 0.0f, 0.0f, 53.0f, 8000.0f, 0x100201, 0xFF, 0);
        }
        player->flags2C4 &= ~0x40000;
        GAME->actor0->flags2C4 &= ~0x40000;
        for (object = GAME->objects8; object < GAME->objects8 + GAME->objectCount3C; object++) {
            if (object->kind94 == 0x87 || object->kind94 == 0x88) {
                fn_8019C7CC(object);
            }
        }
        fn_8009FC80();
        GAME->flagsA8C &= ~0x2000000;
        if (e->value1A2 == 0) {
            fn_8012A1C0(0);
        }
        fn_8012A478();
        fn_8018A744(e, 0);
        player->angle2EC = player->rotation190.y = 3.1415927f;
        GAME->flags118 |= 0x200;
        GAME->flagsAC0 &= ~0x40000000;
        fn_8018B500(0x2E, 3, 1);
        e->state91++;
        break;
    case 5:
        if (fn_8012A4B0()) {
            if (e->value1A2 == 0) {
                if (!fn_8012A200(0)) {
                    break;
                }
                fn_8012A0E4(0, 6);
            }
            e->state91++;
        }
        break;
    case 6:
        fn_8019CF9C(e);
        break;
    }
}

/* A second state machine, on stateCE, 0 to 2, run on every call of state 3 above. State 0 places cameraTarget1AF4 and
   cameraPos1B00 around the player's position19C. State 1 turns the player and the base rotation a little on each call
   and moves the target's z with the cosine (fn_801B527C) of timer9C; once stateCC is past 3 it puts the actor
   fn_8009F844(6) returns at z 8000. State 2 sets fixed base camera values with fn_80004FF8. After each of them the
   horizontal angle from the camera's target to its eye goes to value18 of the first of the records at 0x18. */
void fn_80140338(Ctl *e) {
    Actor *player = PLAYER;
    GameRecord2C *record = GAME->records18;
    GameVec3 position = player->position184;
    GameVec3 out;
    GameVec3 rotation = {0.0f, 0.0f, 0.0f};
    Actor *actor;
    f64 z;

    GAME->value1C00 = GAME->time1BFC = 1.0f;
    GAME->flagsA78 |= 0x8000000;
    switch (e->stateCE) {
    case 0:
        e->timer9C = 0x3C;
        fn_800050EC(0, 0, 1);
        GAME->cameraTarget1AF4.x = player->position19C.x;
        GAME->cameraTarget1AF4.y = player->position19C.y + 150.0f;
        GAME->cameraTarget1AF4.z = player->position19C.z + 90.0f;
        GAME->cameraPos1B00.x = player->position19C.x;
        GAME->cameraPos1B00.y = player->position19C.y + 50.0f;
        GAME->cameraPos1B00.z = player->position19C.z;
        GAME->value1B24 = 250.0f;
        e->timer9C = 0x2D;
        e->stateCE++;
        break;
    case 1:
        GAME->time1BFC = 0.7f;
        if (player->rotation190.y < 0.6108653f) {
            player->rotation190.y += 0.008726646f;
        }
        GAME->baseRotation1B0C.y -= 0.01012291f;
        z = position.z;
        position.z = z + fn_801B527C(++e->timer9C * 0.58f * 3.1415927f / 180.0f) * 0.5;
        fn_800067D0(0, 0x80000, &position, &rotation, NULL, &out, NULL, 0);
        GAME->cameraTarget1AF4.z = out.z;
        if (e->stateCC > 3) {
            actor = fn_8009F844(6);
            if (actor != NULL) {
                player->angle2EC = player->rotation190.y = 3.1415927f;
                actor->position184.x = 0.0f;
                actor->position184.y = 0.0f;
                actor->position184.z = 8000.0f;
                e->stateCE++;
            }
        }
        break;
    case 2:
        actor = fn_8009F844(6);
        if (actor != NULL) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2652.0f, 80.0f, 4437.0f, 0.01f, 12.11f, 750.0f);
            record->value18 = 1.5f;
            actor->rotation190.y = 0.0f;
            actor->flagsD8 |= 0x100;
            player->angle2EC = player->rotation190.y = 3.1415927f;
            e->timer9C = 0x78;
            e->stateCE++;
        }
        break;
    }
    record->value18 = fn_800E91BC(&GAME->at1AB8, &GAME->eye19E8);
}

/* A third one, on stateCD, 0 to 2: calls fn_800F93A4 on the player with 0x74, with 0x77 when timer9E has run out, and
   with 0 once stateCC is past 1. */
void fn_8014066C(Ctl *e) {
    Actor *player = PLAYER;

    switch (e->stateCD) {
    case 0:
        fn_800F93A4(player, 0x74, 0, 1, 10);
        e->timer9E = 0x3C;
        e->stateCD++;
        break;
    case 1:
        if ((s16)--e->timer9E < 0) {
            fn_800F93A4(player, 0x77, 0, 1, 10);
            e->stateCD++;
        }
        break;
    case 2:
        if (e->stateCC > 1) {
            fn_800F93A4(player, 0, 0, 1, 0xF0);
            player->value104 = 1.0f;
            e->stateCD++;
        }
        break;
    }
}
