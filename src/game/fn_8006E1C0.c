#include "game.h"
#include "game_entity.h"

#define GAME ((GameView *)lbl_803381B0)

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0x104];
    u32 flags104;
    u8 pad108[0x118 - 0x108];
    u32 flags118;
    u8 pad11C[0xAB0 - 0x11C];
    u32 flagsAB0;
    u8 padAB4[0x52484 - 0xAB4];
    f32 value52484;
    u8 pad52488[0x524D8 - 0x52488];
    GameVec3 vector524D8;
    GameVec3 vector524E4;
} GameView;

/* The object fn_8006E1C0 updates; only the fields used here. */
typedef struct MovingObject {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 speedA4;
    u8 padA8[0x268 - 0xA8];
    GameVec3 offset268;
    u8 pad274[0x304 - 0x274];
    s32 id304;
    u8 pad308[0x794 - 0x308];
    s8 group794;
    s8 value795;
    u8 pad796[0x7AC - 0x796];
    GameVec3 vector7AC;
    GameVec3 vector7B8;
    GameVec3 vector7C4;
    u8 pad7D0[0x800 - 0x7D0];
    s32 sound800;
    u8 pad804[0x1060 - 0x804];
    GameEntity *owner1060;
} MovingObject;

typedef struct Table38 {
    u8 bytes[0x38];
} Table38;

extern Table38 lbl_80219368[4];

s32 fn_8012A0C4(u16, s32);
int fn_80129E1C(MovingObject *entity, int sound, int b);
s32 fn_8018A114(GameVec3 *position, s32 index);
void fn_800DD9A0(MovingObject *entity, const void *table);
void fn_8006EDB0(MovingObject *e);
void fn_8006F758(MovingObject *e);
void fn_8006FA2C(MovingObject *e);
void fn_8006E95C(MovingObject *e);
GameVec3 fn_8006F674(GameEntity *entity, GameVec3 offset, GameVec3 rotation);
void fn_800E9730(s32 id, GameVec3 *delta, s32 mode, u32 flags);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_80192638(GameVec3 a, GameVec3 b);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

/* Raises offset268.z up to speedA4 in state 1 and lowers it to zero in state 2, turns offset268 (its z times the frame
   step) by the owner's rotation, passes the result to fn_800E9730 and adds it to vector7B8. Sets vector7C4 to the
   position fn_800067D0 returns for the owner minus the owner's vector19C as it was on entry. */
void fn_8006E1C0(MovingObject *e)
{
    GameVec3 delta = { 0.0f, 0.0f, 0.0f };
    GameVec3 vector = { 0.0f, 0.0f, 0.1f };
    f32 dt = GAME->value52484;
    GameEntity *player = &lbl_802C6280;
    s8 i;

    e->vector7C4 = e->owner1060->vector19C;
    switch (e->state91) {
    case 0:
        break;
    case 1:
        if (fn_8012A0C4(e->value795, 3) == 0 && fn_8012A0C4(e->value795, 2) == 0 && fn_8012A0C4(e->value795, 1) == 0) {
            e->sound800 = fn_80129E1C(e, 1, 0);
        }
        if (fn_8018A114(&e->owner1060->vector19C, 14) != 0) {
            e->speedA4 += dt * 0.5f;
            if (e->speedA4 < 18.0f) {
                e->speedA4 = 18.0f;
            }
        }
        e->offset268.z += dt * 0.1f;
        if (e->offset268.z > e->speedA4) {
            e->offset268.z = e->speedA4;
        }
        if (e->id304 != player->id30C && !(GAME->flagsAB0 & 0x80000)) {
            for (i = 0; i < 4; i++) {
                fn_800DD9A0(e, &lbl_80219368[i]);
            }
        }
        fn_8006EDB0(e);
        break;
    case 2:
        e->offset268.z -= dt * 0.3f;
        if (e->offset268.z < 0.0f) {
            GAME->flags118 |= 0x20;
            e->offset268.z = 0.0f;
        }
        break;
    }
    fn_8006F758(e);
    fn_8006FA2C(e);
    fn_8006E95C(e);
    if (GAME->flagsAB0 & 0x4000000) {
        GAME->flags104 |= 0x8000;
    } else {
        GAME->flags104 &= ~0x8000;
    }
    delta = e->offset268;
    delta.z *= dt;
    delta = fn_8006F674(e->owner1060, delta, e->owner1060->transform.rotation);
    fn_800E9730(e->id304, &delta, 1, 0);
    PSVECAdd(&e->vector7B8, &delta, &e->vector7B8);
    fn_800067D0(e->group794, 0x80000, &e->owner1060->transform.position, &e->owner1060->transform.rotation, NULL, &delta,
                NULL, 0);
    PSVECSubtract(&delta, &e->vector7C4, &e->vector7C4);
    e->vector7B8.x = 0.0f;
    e->vector7B8.y = 0.0f;
    if (player->transform.rotation.y > 1.5707964f && player->state7E7 != 0 && player->speed7F0 > 0.0f) {
        e->vector7B8.z = 0.0f;
        vector = e->vector7AC;
        GAME->vector524D8 = e->vector7AC;
        GAME->vector524E4 = e->vector7AC;
    }
    fn_80192638(e->vector7B8, vector);
    e->vector7B8.z = 0.0f;
}
