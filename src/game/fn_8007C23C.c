#include "game.h"
#include "game_entity.h"

void fn_800FA450(GameEntity *, s32);
void fn_800F947C(s32, GameVec3 *, u8);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
f32 fn_8019D704(void);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800A1198(GameEntity *);

/* y and z offsets of the pieces; only the first four rows are read here. */
static const f32 lbl_801FCE98[8][2] = {
    { 15.0f, -15.0f }, { 60.0f, -80.0f }, { 60.0f, 50.0f }, { -30.0f, 50.0f },
    { 70.0f, -50.0f }, { 70.0f, 50.0f }, { 40.0f, 50.0f }, { 10.0f, -50.0f },
};

/* Creates objects 0x20A-0x210 at the entity's position and sets their vector58 from random values, in one of
   four ways chosen by where the player is relative to the entity. With state95 1 it also calls fn_8009F3C4
   and passes mode9B4 on to the result. */
void fn_8007C23C(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *o;
    GameEntity *spawned;
    u32 side;
    u32 i;

    if (e->value82C < 0) {
        if (e->state94 == 0x39) {
            fn_800FA450(player, 3);
        } else {
            fn_800FA450(player, 1);
        }
    }
    fn_800F947C(0, &e->transform.position, e->value831);

    side = 1;
    if (e->transform.position.z - 26.0f <= player->transform.position.z
        && player->transform.position.z <= e->transform.position.z + 26.0f) {
        if (player->transform.position.y >= e->transform.position.y) {
            side = 0;
        }
    } else {
        side = 3;
        if (player->transform.position.z >= e->transform.position.z) {
            side = 2;
        }
    }

    for (i = 0; i < 4; i++) {
        o = fn_800C513C(i + 0x20A, 2, &e->transform.position);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->position90.z = 1.5f;
            o->valueC4 = 0.97f;
            o->value70 = -1.3f;
            switch (side) {
            case 0:
                o->vector58.y = -10.0f - (f32)(i * (fn_8019D630() & 3));
                o->vector58.z = fn_8019D704() * (f32)i;
                break;
            case 1:
                o->vector58.y = (f32)(i * (fn_8019D630() & 3)) + 15.0f;
                o->vector58.z = fn_8019D704() * (f32)i;
                break;
            case 2:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                o->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                break;
            case 3:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                o->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
            o->vector58.z *= 1.5f;
            o->position.y += lbl_801FCE98[i][0];
            o->position.z += lbl_801FCE98[i][1];
            if (i == 0) {
                o->vector74.z = 15.8203125f;
            }
            if (i == 3) {
                o->vector74.z = 7.91015625f;
            }
            o->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
        }
    }

    for (i = 0; i < 3; i++) {
        o = fn_800C513C(i + 0x20E, 2, &e->transform.position);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->position90.z = 1.5f;
            o->value70 = -1.3f;
            o->value88 = (f32)(i + 3) * 360.0f / 4096.0f;
            switch (side) {
            case 0:
                o->vector58.y = -10.0f - (f32)(i * (fn_8019D630() & 7));
                o->vector58.z = (f32)(i * (fn_8019D630() & 1)) + 0.5f;
                break;
            case 1:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 10.0f;
                o->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 0.5f;
                break;
            case 2:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 9.0f;
                o->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                break;
            case 3:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 9.0f;
                o->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
        }
    }

    if (e->state95 == 1) {
        spawned = fn_8009F3C4(0, 0x6B707, 0x75, 0, 0.0f, 0xFF, e->transform.position.x,
                              e->transform.position.y, e->transform.position.z, 0x1202, 0xFF,
                              player->group794);
        if (spawned && e->mode9B4 > 0) {
            spawned->flagsA14 |= 0x80000000;
            spawned->index9B8 = e->mode9B4;
        }
    }
    e->flags7A8 |= 0x80000000;
    fn_800A1198(e);
}
