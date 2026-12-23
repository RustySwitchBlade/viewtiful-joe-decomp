#include "game.h"
#include "game_entity.h"

#define GAME ((GameView *)lbl_803381B0)

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0xAA4 - 0xA7C];
    u32 flagsAA4;
    u8 padAA8[0xAB0 - 0xAA8];
    u32 flagsAB0;
    u8 padAB4[0x1AF8 - 0xAB4];
    f32 cameraTargetY1AF8;
    u8 pad1AFC[0x1BA8 - 0x1AFC];
    f32 value1BA8;
    f32 value1BAC;
    u8 pad1BB0[0x1BB4 - 0x1BB0];
    f32 value1BB4;
    u8 pad1BB8[0x1BC0 - 0x1BB8];
    f32 value1BC0;
    u8 pad1BC4[0x1BC8 - 0x1BC4];
    f32 value1BC8;
    u8 pad1BCC[0x1BFC - 0x1BCC];
    f32 value1BFC;
    f32 value1C00;
} GameView;

/* The owner of the object; only the fields used here. */
typedef struct Owner {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x184 - 0x88];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x794 - 0x19C];
    s8 group794;
} Owner;

/* The object these functions update; only the fields used here. */
typedef struct MovingObject {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x91 - 0x88];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 angle9C;
    s16 step9E;
    u8 padA0[0xAC - 0xA0];
    f32 speedAC;
    u8 padB0[0x9C4 - 0xB0];
    s16 mode9C4;
    u8 pad9C6[0xA14 - 0x9C6];
    u32 flagsA14;
    u8 padA18[0x1060 - 0xA18];
    Owner *owner1060;
} MovingObject;

/* What fn_8019D610 returns; only the fields used here. */
typedef struct ModelNode {
    f32 matrix[3][4];
    u8 pad30[0x60 - 0x30];
    GameVec3 position60;
} ModelNode;

/* The objects fn_8006F880 spawns; only the fields used here. */
typedef struct SpawnedObject {
    u8 pad0[0x40];
    GameVec3 position40;
    u8 pad4C[0x74 - 0x4C];
    GameVec3 rotation74;
    u8 pad80[0x94 - 0x80];
    f32 value94;
    f32 value98;
    u8 pad9C[0xC4 - 0x9C];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 value10C;
    u8 pad110[0x258 - 0x110];
    u8 link258[4];
} SpawnedObject;

/* fn_8006DE00's position constant, (0, 10, 0). */
extern const GameVec3 lbl_801FC17C;

f64 fn_801B527C(f64);
u32 fn_8019D630(void);
f32 fn_8019D704(void);
SpawnedObject *fn_800C503C(s32 type, s32 a, u32 b, s32 c);
void fn_800EA618(void *link, MovingObject *object, s32 mode);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
ModelNode *fn_8019D610(u32, s32);
void PSMTXMultVec(f32 (*m)[4], GameVec3 *in, GameVec3 *out);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_80003480(void);
void fn_80005108(s32, s32);
void fn_8006FCEC(s32 mode);

/* While mode9C4 is 1, adds 0.009 times fn_801B527C of angle9C (in degrees) to the x rotation and advances the angle by
   step9E. Each full turn raises the step by 10; once it reaches 30, puts the object back at (0, 10, 0) with no x rotation
   and clears mode9C4. */
void fn_8006F758(MovingObject *e)
{
    GameVec3 start = lbl_801FC17C;

    if (e->mode9C4 == 1) {
        f64 angle = e->transform.rotation.x;

        e->transform.rotation.x = angle + fn_801B527C(e->angle9C * GAME_PI / 180.0f) * 0.009f;
        e->angle9C += e->step9E;
        if (e->angle9C > 360) {
            e->angle9C -= 360;
            e->step9E += 10;
            if (e->step9E >= 30) {
                e->transform.rotation.x = 0.0f;
                e->mode9C4 = 0;
                e->transform.position = start;
            }
        }
    }
}

/* Unless bit 0x40000000 of the game's word AA4 is set, goes through two offsets and, for each where fn_8019D630() % 5 is 0,
   creates an object of type 0x12D, passes its link258 to fn_800EA618 with this object, moves it by the offset, whose y is
   raised by 50 times fn_8019D704's result, and sets its rotation, flags and other values. */
void fn_8006F880(MovingObject *e)
{
    GameVec3 offsets[2] = { { -200.0f, 0.0f, -450.0f }, { 200.0f, 0.0f, -450.0f } };
    SpawnedObject *object;
    s16 i;

    if (!(GAME->flagsAA4 & 0x40000000)) {
        for (i = 0; i < 2; i++) {
            if ((u8)(fn_8019D630() % 5) == 0) {
                object = fn_800C503C(0x12D, 0, e->value84, 0);
                if (object != NULL) {
                    fn_800EA618(object->link258, e, -1);
                    offsets[i].y += fn_8019D704() * 50.0f;
                    PSVECAdd(&object->position40, &offsets[i], &object->position40);
                    object->rotation74.x = -1.5707964f;
                    object->rotation74.y = GAME_PI;
                    object->rotation74.z = -1.5707964f;
                    object->flagsD0 |= 0x80;
                    object->value94 = e->speedAC + 3.5f;
                    object->value98 = 8.0f;
                    object->value10C = 0x1040100;
                    object->valueC4 = 0.86f;
                    object->valueD4 = -1;
                }
            }
        }
    }
}

/* Does nothing in state 2. While bit 0x80000 of the game's word AB0 is set and bit 0x20000000 of flagsA14 is clear, passes
   a point offset from the owner, or from the node fn_8019D610 returns, to fn_80004FF8 and sets bit 0x8000000 of
   flagsA14; otherwise, if that bit is set, calls fn_8006FCEC and clears it. Then sets the game's 1BAC and 1BC0 by the
   player's rotation if bit 0x20000000 is clear and the owner's z is 400 to 1400 below the player's, or else zeroes them
   together with 1BA8, 1BB4 and 1BC8. */
void fn_8006FA2C(MovingObject *e)
{
    GameVec3 point = { 0.0f, 250.0f, -300.0f };
    GameEntity *player = &lbl_802C6280;
    Owner *owner = e->owner1060;
    f32 distance = 0.0f;

    if (e->state91 == 2) {
        return;
    }
    if ((GAME->flagsAB0 & 0x80000) && !(e->flagsA14 & 0x20000000)) {
        if (GAME->flagsAA4 & 0x40000000) {
            ModelNode *node = fn_8019D610(owner->value84, 0);

            point.x = node->position60.x;
            point.y = node->position60.y + 250.0f;
            point.z = node->position60.z - 590.0f;
            PSMTXMultVec(node->matrix, &point, &point);
            GAME->flagsA78 |= 0x400000;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(point.x, point.y, point.z, 0.46f, 4.33f, 650.0f);
            GAME->value1BFC = 0.2f;
            GAME->value1C00 = 0.2f;
            GAME->flagsA78 |= 0x8000000;
            e->flagsA14 |= 0xA000000;
        } else {
            f32 y;

            e->flagsA14 |= 0x8000000;
            fn_800067D0(owner->group794, 0x80000, &owner->position184, &owner->rotation190, &point, &point, NULL, 0);
            fn_800050EC(0, 0, 1);
            y = point.y;
            if (y > 500.0f) {
                y = 500.0f;
            }
            fn_80004FF8(point.x, y, point.z, 0.29f, 3.87f, 860.0f);
            GAME->value1BFC = 0.2f;
            GAME->value1C00 = 0.2f;
            GAME->flagsA78 |= 0x8000000;
            GAME->cameraTargetY1AF8 = point.y;
        }
    } else if (e->flagsA14 & 0x8000000) {
        fn_8006FCEC(1);
        e->flagsA14 &= ~0x8000000;
    }
    if (!(e->flagsA14 & 0x20000000)) {
        distance = e->owner1060->transform.position.z - player->transform.position.z;
        if (distance < -400.0f && distance > -1400.0f) {
            if (player->transform.rotation.y > 1.5707964f) {
                GAME->value1BAC = -100.0f;
                GAME->value1BC0 = 0.4f;
            } else {
                GAME->value1BAC = -200.0f;
                GAME->value1BC0 = 0.0f;
            }
            return;
        }
    }
    GAME->value1BC8 = 0.0f;
    GAME->value1BA8 = 0.0f;
    GAME->value1BAC = 0.0f;
    GAME->value1BB4 = 0.0f;
    GAME->value1BC0 = 0.0f;
}

void fn_8006FCE8(void)
{
}

/* Does nothing in mode 2. Otherwise clears four bits of the game's word A78, sets 1BFC and 1C00 back to 1, and calls
   fn_800050EC with 0 in mode 0 or 1 in mode 1. */
void fn_8006FCEC(s32 mode)
{
    if (mode == 2) {
        return;
    }
    GAME->flagsA78 &= ~0x1A400000;
    GAME->value1BFC = 1.0f;
    GAME->value1C00 = 1.0f;
    fn_80003480();
    if (mode == 0) {
        fn_800050EC(0, 2, 0);
    } else if (mode == 1) {
        fn_800050EC(0, 2, 1);
    }
    fn_80005108(0, 1);
}
