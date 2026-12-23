#include "game.h"
#include "game_entity.h"

void fn_800F947C(s32, GameVec3 *, u8);
s32 fn_80129E1C(GameEntity *, s32, s32);
void fn_800FA450(GameEntity *, s32);
void fn_800A1198(GameEntity *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
f32 fn_8019D704(void);

/* y and z offsets of the pieces; only the first four rows are read here. */
static const f32 lbl_801FC9A8[8][2] = {
    { 95.0f, 0.0f }, { 55.0f, -30.0f }, { 35.0f, 30.0f }, { 15.0f, 0.0f },
    { 70.0f, -30.0f }, { 70.0f, 30.0f }, { 40.0f, 0.0f }, { 10.0f, 0.0f },
};

/* Creates objects 0x20A-0x20D at the entity's position, or 0x211-0x217 with state94 0x39, and sets their
   vector58 from random values, in one of four ways chosen by where the player is relative to the entity. */
void fn_80076A7C(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *o;
    u32 side;
    u32 i;

    if (e->value82C < 0 && e->state94 == 0x39) {
        fn_800FA450(player, 1);
    }

    fn_80129E1C(e, 3, 0);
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
        if (e->state94 == 0x39) {
            o = fn_800C513C(i + 0x211, 2, &e->transform.position);
        } else {
            o = fn_800C513C(i + 0x20A, 2, &e->transform.position);
        }
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->value70 = -1.3f;
            o->position90.z = 1.5f;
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
            o->position.y += lbl_801FC9A8[i][0];
            o->position.z += lbl_801FC9A8[i][1];
            o->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
        }
    }

    if (e->state94 == 0x39) {
        for (i = 0; i < 3; i++) {
            if (e->state94 == 0x39) {
                o = fn_800C513C(i + 0x215, 2, &e->transform.position);
            } else {
                o = fn_800C513C(i + 0x20E, 2, &e->transform.position);
            }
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
    }

    e->flags7A8 |= 0x80000000;
    fn_800A1198(e);
}
