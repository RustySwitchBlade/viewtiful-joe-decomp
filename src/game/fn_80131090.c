/* A stage script, keyed on the controller's state and timer: sets the player up, spawns an object
   (objD8), then moves it in steps of 1/120 of the way to x 0, y 450 and the player's z + 700 while
   the camera target follows it. The pool 0x802069D8..0x80206A58 is this function's. */
#include "game.h"

/* The entity fields this file touches, by offset: the player, the spawned object and the two it
   links at 0x1060/0x1064. fn_8011C894 returns a different, 0x7C8-byte record, of which only
   flags8C is used here. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0xA4 - 0x90];
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 vector19C;
    u8 pad1A8[0x2EC - 0x1A8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0xA14 - 0x7AC];
    u32 flagsA14;
    u8 padA18[0x1060 - 0xA18];
    struct Actor *part1060;
    struct Actor *part1064;
} Actor;

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u8 pad9E[0xA0 - 0x9E];
    s16 handleA0;
    u8 padA2[0xA4 - 0xA2];
    f32 valueA4;
    f32 valueA8;
    f32 valueAC;
    f32 speedB0;
    GameVec3 stepB4;
    GameVec3 positionC0;
    u8 padCC[0xD8 - 0xCC];
    Actor *objD8;
    u8 padDC[0x1A0 - 0xDC];
    s16 handle1A0;
} Ctl;

/* The first GameRecord2C (game.h) of the array at Game+0x18; only value18 is used here, set to an
   angle from fn_800E91BC. */
typedef struct {
    u8 pad0[0x18];
    f32 value18;
} CamTarget;

/* The block at Game+0xDF20: a flag word and a position, set here to the spawned object's
   vector19C projected to the screen by fn_8019D768. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0x18];
    CamTarget *camera18;
    u8 pad1C[0xA78 - 0x1C];
    u32 flagsA78;
    u8 padA7C[0xA88 - 0xA7C];
    u32 flagsA88;
    u8 padA8C[0xA98 - 0xA8C];
    u32 flagsA98;
    u8 padA9C[0x19E8 - 0xA9C];
    GameVec3 position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;
    u8 pad1AC4[0x1AF4 - 0x1AC4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    f32 value1B0C;
    f32 value1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0xDF20 - 0x1C04];
    Marker markerDF20;
    u8 padDF30[0x52478 - 0xDF30];
    f32 value52478;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void fn_800F93A4(Actor *, s32, s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_8009FEC0(s32, s32, s32);
Actor *fn_8011C894(s32);
void fn_80131AAC(Ctl *, s32);
s32 fn_80129D10(s32, s32);
s32 fn_8012A2E8(s32, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, s32, GameVec3 *, s32, s32);

void fn_80131090(Ctl *e) {
    GameVec3 out;
    GameVec3 pos;
    CamTarget *cam = GW->camera18;
    Marker *marker = &GW->markerDF20;
    Actor *p = PLAYER;
    Actor *a;

    switch (e->state91) {
    case 0:
        p->angle2EC = p->rotation190.y = 0.0f;
        fn_800F93A4(p, 0x74, 0, 1, 5);
        e->handleA0 = fn_80005378(2, 0x5A, 40.0f);
        e->timer9C = 0x50;
        fn_8009FEC0(0x18, 3, 6);
        fn_8009FEC0(0x6A, 3, 6);
        fn_8009FEC0(0x6B, 3, 6);
        fn_8009FEC0(0x93, 3, 6);
        {
            Actor *object = fn_8011C894(0x204);

            if (object != NULL) {
                object->flags8C |= 4;
            }
        }
        fn_80131AAC(e, 0);
        e->handle1A0 = fn_80129D10(1, 0x1F);
        e->valueAC = GW->cameraTarget1AF4.y;
        fn_8012A2E8(0, 0x258, 0);
        e->state91++;
        break;
    case 1:
        GW->cameraTarget1AF4.y += 4.0f;
        if (--e->timer9C < 0) {
            e->state91++;
            GW->cameraTarget1AF4.y = e->valueAC;
        }
        break;
    case 2:
        a = fn_8009F3C4(-1, 0x86B747, 0x18, 0, 0xFF, -1.5707964f, 240.0f, 2230.0f, 24840.0f, 0x300201, 0xFF, 0);
        if (a != NULL) {
            a->part1060->flags8C |= 0x40;
            a->part1064->flags8C |= 0x40;
            e->objD8 = a;
            fn_800FE8C0(a, 6, 0);
            e->state91++;
        }
        break;
    case 3:
        if (e->objD8 != NULL) {
            GW->flagsA88 |= 0x80000;
            e->objD8->flags8C &= ~0x00800000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(e->objD8->vector19C.x, e->objD8->vector19C.y - 300.0f, e->objD8->vector19C.z, 0.78f, 0.0f, 400.0f);
            cam->value18 = fn_800E91BC(&GW->position1AB8, &GW->position19E8);
            e->timer9C = 0x78;
            e->objD8->flagsA14 |= 0x10000000;
            e->state91++;
        }
        break;
    case 4:
        fn_80131AAC(e, 1);
        GW->flagsA98 |= 0x80000000;
        GW->value52478 = 0.5f;
        e->state91++;
        break;
    case 5:
        GW->flagsA98 |= 0x100;
        marker->flags |= 1;
        fn_8019D768(e->objD8->vector19C, &marker->position);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(e->objD8->vector19C.x, e->objD8->vector19C.y, e->objD8->vector19C.z, 0.78f, 0.0f, 560.0f);
        cam->value18 = fn_800E91BC(&GW->position1AB8, &GW->position19E8);
        if (--e->timer9C < 0) {
            GW->value52478 = 1.0f;
            GW->flagsA98 &= ~0x80000000;
            GW->flagsA98 &= ~0x100;
            marker->flags &= ~1;
            e->objD8->flags7A8 |= 0x20;
            e->objD8->flagsA14 |= 0x10000000;
            e->stepB4.z = p->position184.z + 700.0f - e->objD8->position184.z;
            e->stepB4.x = (e->objD8->position184.x - 0.0f) / 120.0f;
            e->stepB4.y = (e->objD8->position184.y - 450.0f) / 120.0f;
            e->stepB4.z /= 120.0f;
            e->objD8->flags8C &= ~0x00800000;
            e->timer9C = 0x78;
            e->valueA4 = 0.78f;
            e->valueA8 = 0.56f;
            e->objD8->flags8C &= ~0x2000;
            e->state91++;
        }
        break;
    case 6:
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 1.0f;
        GW->value1C00 = 0.4f;
        pos = e->objD8->position184;
        fn_800067D0(e->objD8->group794, 0x80000, &pos, &e->objD8->rotation190, 0, &out, 0, 0);
        GW->cameraTarget1AF4 = out;
        GW->cameraTarget1AF4.y += 50.0f;
        e->positionC0 = p->position184;
        e->speedB0 += 5.0f;
        e->positionC0.z += e->speedB0;
        fn_800067D0(p->group794, 0x80000, &e->positionC0, &p->rotation190, 0, &out, 0, 0);
        GW->cameraPos1B00 = out;
        GW->cameraPos1B00.y = e->objD8->position.y + 50.0f;
        GW->value1B0C += -0.0034906587f;
        GW->value1B10 += -0.0058177644f;
        GW->value1B24 -= 0.6666667f;
        e->objD8->rotation190.x += fn_800E9408(e->objD8->rotation190.x, 0.87266463f, 0.0072722053f);
        while (e->objD8->rotation.x >= 3.1415927f) {
            e->objD8->rotation.x -= 6.2831855f;
        }
        while (e->objD8->rotation.x <= -3.1415927f) {
            e->objD8->rotation.x += 6.2831855f;
        }
        e->objD8->rotation190.y -= 0.01308997f;
        e->objD8->position184.x -= e->stepB4.x;
        if (e->objD8->position184.x < 0.0f) {
            e->objD8->position184.x = 0.0f;
        }
        if (e->objD8->position184.y > 350.0f) {
            e->objD8->position184.y -= e->stepB4.y;
        }
        e->objD8->position184.z += e->stepB4.z;
        e->timer9C--;
        cam->value18 = fn_800E91BC(&GW->position1AB8, &GW->position19E8);
        if (e->timer9C < 0) {
            e->timer9C = 0;
            e->state91++;
        }
        break;
    case 7:
        pos = e->objD8->position184;
        fn_800067D0(e->objD8->group794, 0x80000, &pos, &e->objD8->rotation190, 0, &out, 0, 0);
        GW->cameraTarget1AF4 = out;
        GW->cameraTarget1AF4.y += 50.0f;
        e->positionC0 = p->position184;
        e->positionC0.z += e->speedB0;
        fn_800067D0(p->group794, 0x80000, &e->positionC0, &p->rotation190, 0, &out, 0, 0);
        GW->cameraPos1B00 = out;
        GW->cameraPos1B00.y = e->objD8->position.y + 50.0f;
        cam->value18 = fn_800E91BC(&GW->position1AB8, &GW->position19E8);
        if (--e->timer9C < 0) {
            e->objD8->valueA4 = 0.0f;
            fn_800FE8C0(e->objD8, 1, 8);
            e->timer9C = 0x50;
            e->state91++;
        }
        break;
    case 8:
        e->timer9C--;
        e->objD8->rotation190.x += fn_800E9408(e->objD8->rotation190.x, 0.17453294f, 0.0034906587f);
        while (e->objD8->rotation.x >= 3.1415927f) {
            e->objD8->rotation.x -= 6.2831855f;
        }
        while (e->objD8->rotation.x <= -3.1415927f) {
            e->objD8->rotation.x += 6.2831855f;
        }
        if (e->timer9C < 0) {
            e->state91 = 9;
        }
        break;
    case 9:
        e->state90 = 6;
        break;
    }
}
