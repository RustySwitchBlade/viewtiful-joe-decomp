#include "game.h"

typedef struct {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0xA4 - 0x92];
    f32 timer;
    u8 padA8[0xD2 - 0xA8];
    s16 valueD2;
    u8 padD4[0xDC - 0xD4];
    GameEntity *actor;
    u8 padE0[0xE4 - 0xE0];
    GameEntity *actorE4;
    u8 padE8[0x198 - 0xE8];
    s32 fade;
} StageCtl;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0x12C - 0x11C];
    u32 flags12C;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

s32 fn_8012A200(s32);
s32 fn_8012A4B0(void);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
GameEntity *fn_800F4A80(s32, s32);
void fn_800A0400(void);
void fn_8012A368(s32);
void fn_8018AB50(void *, f32, f32, f32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_80005490(s32);
s32 fn_80005378(s32, s32, f32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8018F10C(s32, GameVec3 *, s32, u32, s32, f32, f32);
void fn_8018A744(void *, s32);
s32 fn_8019C7CC(void *);
void fn_8018B180(s32, s32);
s32 fn_8019CF9C(void *);

/* Four-state stage script: places the player and the actor at startZ, raises both, and finishes once the
 * player's z passes endZ. The positions and the type given to fn_8018F10C depend on the game's modeC8C. */
void fn_80149430(StageCtl *e)
{
    GameVec3 point;
    GameVec3 origin;
    GameVec3 camera;
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;
    GameEntity *other = e->actorE4;
    GameEntity *entity;
    f32 startZ;
    f32 endZ;
    s32 type;

    if (lbl_803381B0->modeC8C == 4) {
        startZ = 8005.0f;
        endZ = 8500.0f;
        origin.x = 3309.0f;
        origin.y = 0.0f;
        origin.z = 5014.0f;
        camera.x = 3257.0f;
        camera.y = 120.0f;
        camera.z = 4679.0f;
        type = 0x8246;
    } else {
        startZ = 8316.0f;
        endZ = 9225.0f;
        origin.x = 2536.0f;
        origin.y = 0.0f;
        origin.z = 4721.0f;
        camera.x = 2533.0f;
        camera.y = 120.0f;
        camera.z = 4702.0f;
        type = 0x82E6;
    }

    switch (e->state) {
    case 0:
        if (fn_8012A200(0) == 0) break;
        if (lbl_803381B0->modeC8C == 4 && fn_8012A4B0() == 0) break;
        if (fn_800E2A20(e->fade) == 0) break;
        fn_800E2A5C(e->fade);
        fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
        if (lbl_803381B0->modeC8C == 4) {
            fn_8012A0E4(0, 0);
            entity = fn_800F4A80(0xD8, 1);
            if (entity != NULL) entity->flags8C &= ~4;
            fn_800A0400();
            fn_8012A368(3);
        } else {
            fn_8012A0E4(0, 8);
        }
        fn_8018AB50(player, 0.0f, startZ, 0.0f, 0);
        fn_800F93A4(player, 0x30, 0, 1, 0);
        player->limit2E0 = 32000.0f;
        player->referenceY = -32000.0f;
        player->transform.rotation.y = 0.0f;
        player->flags8C &= ~0x3000;
        lbl_803381B0->flagsA80 |= 0x20C0000;
        actor->position184.x = 0.0f;
        actor->position184.y = 0.0f;
        actor->position184.z = startZ;
        actor->flags8C &= ~6;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(camera.x, camera.y, camera.z, -0.17f, 4.33f, 530.0f);
        e->timer = 0.0f;
        e->state++;
        break;
    case 1:
        e->timer += 1.0f;
        if (e->timer > 50.0f) {
            player->value7EC = 20.0f;
            player->flags7A8 |= 0x20;
            lbl_803381B0->flagsA80 &= ~0x2000000;
            lbl_803381B0->flagsA80 &= ~0xC0000;
            actor->flags8C |= 6;
            fn_80005490(e->valueD2);
            fn_80005378(2, 0x3C, 40.0f);
            if (other != NULL) {
                fn_800FE8D8(other, 1, 1, 0, 0);
                other->flags8C |= 4;
                other->value7AC = -5.0f;
                other->angle7B0 = 10.0f;
                other->value7B4 = -2.0f;
                other->index9C = 0x78;
            }
            point.x = origin.x;
            point.y = origin.y;
            point.z = origin.z;
            fn_8018F10C(type, &point, actor->alpha277, 6, 10, 2.0f, 1.0f);
            e->state++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        fn_80005078(player->vector19C.x, player->vector19C.y, player->vector19C.z, lbl_803381B0->position19E8.x,
                    lbl_803381B0->position19E8.y, lbl_803381B0->position19E8.z);
        player->flags8C &= ~0x3000;
        player->position184.y += 19.0f;
        actor->position184.y += 20.0f;
        if (actor->position184.y > 1000.0f) actor->position184.y = 1000.0f;
        e->timer += 1.0f;
        if (!((s32)e->timer & 0xA)) {
            point.x = origin.x;
            point.y = origin.y;
            point.z = origin.z;
            fn_8018F10C(type, &point, actor->alpha277, 6, 10, 2.0f, 1.0f);
        }
        if (actor->position184.y >= 1000.0f) e->state++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80005078(player->vector19C.x, player->vector19C.y, player->vector19C.z, lbl_803381B0->position19E8.x,
                    lbl_803381B0->position19E8.y, lbl_803381B0->position19E8.z);
        player->flags8C &= ~0x3000;
        player->position184.y += 10.0f;
        player->position184.z += 10.0f;
        if (player->position184.z > endZ) {
            fn_8018A744(e, 0);
            fn_800FE8C0(player, 1, 0xF);
            player->flags8C |= 0x3000;
            fn_8019C7CC(e->actor);
            if (lbl_803381B0->modeC8C == 4) {
                entity = fn_800F4A80(0xD8, 1);
                if (entity != NULL) entity->flags8C |= 4;
                fn_8018B180(0x800, 1);
                GAME_WORDS->flags12C |= 0x10000000;
            } else {
                fn_8018B180(1, 1);
                GAME_WORDS->flags118 |= 0x40;
            }
            fn_8019CF9C(e);
        }
        break;
    }
}
