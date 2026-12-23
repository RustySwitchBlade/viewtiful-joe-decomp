#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 count9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 timer;
    u8 padA8[0xB0 - 0xA8];
    f32 startY;
    u8 padB4[0xD0 - 0xB4];
    s32 handleD0;
    u8 padD4[0xDC - 0xD4];
    GameEntity *actor;
    GameEntity *actorE0;
    u8 padE4[0xE8 - 0xE4];
    void *objectE8;
    u8 padEC[0x198 - 0xEC];
    s32 fade;
} StageCtl;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x1B0C];
    f32 value1B0C;
} GameValues;
#define GAME_VALUES ((GameValues *)lbl_803381B0)

void fn_800D75D4(s32);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_8018AB50(void *, f32, f32, f32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_80005490(s32);
void fn_8012A368(s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_8018F10C(s32, GameVec3 *, s32, u32, s32, f32, f32);
s32 fn_8019C7CC(void *);
void fn_8012A1C0(s32);

/* Five-state stage script: waits for two flags of Game, places the player, then raises the player and the
 * actor step by step, and finally resets state91 and advances state90. */
void fn_80148EC8(StageCtl *e)
{
    GameVec3 point;
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;
    GameEntity *other = e->actorE0;
    void *object = e->objectE8;

    switch (e->state91) {
    case 0:
        if (lbl_803381B0->flagsA90 & 0x1000000) {
            if (lbl_803381B0->flagsC58 & 0x8000000) fn_800D75D4(0xD);
            fn_80129D10(1, 0xF);
            lbl_803381B0->flagsA90 |= 0x800000;
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 1:
        if (lbl_803381B0->flagsA70 & 0x400) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xB9, 4, 6);
            fn_8009FEC0(0xD8, 4, 6);
            fn_8009FEC0(0x89, 3, 6);
            fn_8009FEC0(0xBE, 4, 6);
            fn_8009FEC0(0x26, 4, 6);
            lbl_803381B0->flagsA80 &= ~0x2C00100;
            fn_8018AB50(player, -3900.0f, 16200.0f, 0.0f, 0);
            fn_800F93A4(player, 0x74, 0, 1, 0);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x78, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2247.0f, -3750.0f, 12858.0f, -0.03f, 5.2f, 1000.0f);
            e->handleD0 = fn_80005378(2, -1, 20.0f);
            fn_8012A368(0xB);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        e->timer += 1.0f;
        if (e->timer > 120.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2333.0f, -3780.0f, 12512.0f, -0.83f, 5.52f, 400.0f);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 3:
        e->timer += 1.0f;
        if (e->timer > 90.0f) {
            fn_80005490((s16)e->handleD0);
            fn_80005378(2, 0x3C, 40.0f);
            e->handleD0 = fn_80005378(2, -1, 10.0f);
            actor->flags8C |= 6;
            player->flags7A8 |= 0x20;
            player->flags8C &= ~0x2000;
            fn_800F93A4(player, 0x30, 0, 1, 0);
            if (other != NULL) {
                fn_800FE8D8(other, 1, 1, 0, 0);
                other->value7AC = 0.0f;
                other->angle7B0 = 10.0f;
                other->value7B4 = 5.0f;
                other->index9C = 0x3C;
            }
            point.x = 2334.0f;
            point.y = -3900.0f;
            point.z = 12516.0f;
            fn_8018F10C(0x82E6, &point, actor->alpha277, 6, 10, 2.0f, 1.0f);
            e->count9C = 0;
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 4:
        GAME_VALUES->value1B0C += 0.05f;
        if (GAME_VALUES->value1B0C > 1.0f) GAME_VALUES->value1B0C = 1.0f;
        actor->position184.y += 20.0f;
        if (actor->position184.y > e->startY + 1000.0f) actor->position184.y = e->startY + 1000.0f;
        player->position184.y += 19.0f;
        player->position184.z = 16200.0f;
        if (player->position184.y > -2920.0f) player->position184.y = -2920.0f;
        e->timer += 1.0f;
        if (!((s32)e->timer & 0xA)) {
            point.x = 2334.0f;
            point.y = -3900.0f;
            point.z = 12516.0f;
            fn_8018F10C(0x82E6, &point, actor->alpha277, 6, 10, 1.0f, 1.0f);
        }
        e->count9C++;
        if (e->count9C == 0xB && object != NULL) fn_8019C7CC(object);
        if (e->timer > 100.0f) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x14, 0);
            fn_8012A1C0(0);
            e->timer = 0.0f;
            e->state90++;
            e->state91 = 0;
        }
        break;
    }
}
