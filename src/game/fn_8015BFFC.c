#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer;
} StageCtl;

/* What fn_8019D610 returns: only its position is used here. */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;

/* The object lbl_80338248 points at: a flag word and a screen position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x124];
    u32 flags124;
    u8 pad128[0x1AF4 - 0x128];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1B28 - 0x1B00];
    f32 value1B28;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

extern Marker *lbl_80338248;

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
s32 fn_800D7A54(void *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A368(s32);
s32 fn_8012A4B0(void);
s32 fn_8012A4FC(s32, s32);
void fn_8012A548(s32, s32);
s32 fn_8012A584(s32, s32);
void fn_8012A5D0(s32, f32);
s32 fn_8012A650(void);
void fn_8018996C(void *, u32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8018AB50(void *, f32, f32, f32, s32);
s32 fn_8018ADAC(void *, s32);
s32 fn_8018AF60(void *, s32);
void fn_8019CF9C(void *);
ModelNode *fn_8019D610(u32, s32);
void fn_8019D768(GameVec3, GameVec3 *);

/* A script on the controller's state, 0 to 7 and then 100 to 102: places the player, moves it along z until its
   y is at most -290, then copies a model node's position to the camera target while value1B28 falls to 17. */
void fn_8015BFFC(StageCtl *e)
{
    GameEntity *player = &lbl_802C6280;
    ModelNode *model;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        if (GAME_WORDS->flags124 & 0x10) {
            fn_8012A4FC(0, 0);
            fn_8019CF9C(e);
            break;
        }
        GAME_WORDS->flags124 |= 0x10;
        fn_8018A344(1, 3);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(220.0f, -99.0f, 349.0f, 0.18f, 4.96f, 560.0f);
        e->state++;
    case 1:
        if (fn_800D7A54(e) != 0) {
            player->position184.x = 0.0f;
            player->position184.y = -250.0f;
            player->position184.z = 4800.0f;
            player->transform.rotation.y = 0.0f;
            fn_800F93A4(player, 6, 0, 0, 6);
            player->value7EC = 17.0f;
            player->flags7A8 |= 0x20;
            lbl_803381B0->flagsA80 |= 0xC0000;
            player->flags8C &= ~0x1000;
            fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
            fn_8012A1C0(0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (++e->timer > 30) {
            fn_8012A5D0(0, 2.71f);
            fn_8012A368(0);
            player->flags7A8 &= ~0x20;
            lbl_803381B0->flagsA80 &= ~0xC0000;
            model = fn_8019D610(player->value84, 4);
            lbl_80338248->flags |= 1;
            fn_8019D768(model->position, &lbl_80338248->position);
            lbl_803381B0->flagsA98 |= 0x40;
            e->timer = 0;
            e->state++;
        }
        break;
    case 4:
        if (player->value7EC > 0.0f) {
            player->value7EC += 1.4f;
        } else {
            player->value7EC += 0.7f;
        }
        player->position184.z += 8.0f;
        if (player->position184.y <= -290.0f) {
            fn_800F93A4(player, 1, 0, 0, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 5:
        if (e->timer++ > 2) {
            fn_800F93A4(player, 0x51, 0, 1, 0xA);
            fn_8018996C(player, 0);
            lbl_80338248->flags &= ~1;
            lbl_803381B0->flagsA98 |= 0x100;
            player->flags8C |= 0x1000;
            lbl_803381B0->flagsA98 &= ~0x40;
            model = fn_8019D610(player->value84, 2);
            fn_800050EC(0, 0, 0);
            fn_80005078(model->position.x, model->position.y, model->position.z, lbl_803381B0->position19E8.x,
                        lbl_803381B0->position19E8.y, lbl_803381B0->position19E8.z);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.1f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 6:
        model = fn_8019D610(player->value84, 2);
        GAME_WORDS->cameraTarget1AF4.x = model->position.x;
        GAME_WORDS->cameraTarget1AF4.y = model->position.y;
        GAME_WORDS->cameraTarget1AF4.z = model->position.z;
        GAME_WORDS->value1B28 -= 3.0f;
        if (GAME_WORDS->value1B28 <= 17.0f) {
            GAME_WORDS->value1B28 = 17.0f;
        }
        if (++e->timer > 60) {
            e->timer = 0;
            e->state++;
        }
    case 7:
        if (fn_8012A650() != 0) {
            e->state = 100;
        }
        break;
    case 100:
        fn_8012A548(0, 0);
        e->state++;
        break;
    case 101:
        if (fn_8012A584(0, 0) != 0 && fn_8018AF60(e, 4) == 0) {
            fn_8012A4FC(0, 0);
            fn_8018AB50(player, -299.0f, 5300.0f, 0.0f, 1);
            fn_8018A744(e, 4);
            e->state++;
        }
        break;
    case 102:
        if (fn_8012A4B0() != 0) {
            fn_8019CF9C(e);
        }
        break;
    }
}
