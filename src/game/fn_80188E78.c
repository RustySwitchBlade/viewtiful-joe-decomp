#include "game.h"

/* One 0x40-byte row per value of the index argument. */
typedef struct Row493AC {
    s32 mode; /* 0: neither call is made; 1: fn_80004FF8; anything else: fn_80005078 */
    f32 first[6];
    f32 second[6];
    f32 value34;
    f32 value38;
    f32 angle3C;
} Row493AC;

typedef struct StageCtl {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    s16 timerA2;
    u8 padA4[0xD8 - 0xA4];
    GameEntity *objs[2];
} StageCtl;

/* Fields of Game by offset. stageC8C is game.h's modeC8C, read here as signed; game.h does not name the others. */
typedef struct GameWords {
    u8 pad0[0xC8C];
    s8 stageC8C;
    s8 areaC8D;
    u8 padC8E[0x1AF8 - 0xC8E];
    f32 cameraTargetY1AF8;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

typedef struct Flags17C {
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 b26 : 1;
    u32 b25 : 1;
    u32 b24 : 1;
    u32 b23 : 1;
    u32 b22 : 1;
    u32 b21 : 1;
    u32 b20 : 1;
    u32 b19 : 1;
    u32 rest : 19;
} Flags17C;
#define FLAGS17C(p) ((Flags17C *)&(p)->flags17C)

typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

extern GameEntity lbl_802C6280;
extern Row493AC lbl_802493AC[7];
extern s32 lbl_8024956C[];

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_8009FEC0(s32, s32, s32);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800EA618(void *, GameEntity *, int);
GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018A344(s32, s32);
s32 fn_80192A6C(void);
void fn_8019C7CC(void *);
ModelNode *fn_8019D610(u32, s32);

/* A sequence stepped by state92 (0 to 8), set up from row `index`; returns 1 once the last step has run out. */
s32 fn_80188E78(StageCtl *e, s32 index) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj0 = e->objs[0];
    GameEntity *obj1 = e->objs[1];
    GameRecord2C *record = lbl_803381B0->records18;
    Row493AC *row = &lbl_802493AC[index];

    switch (e->state92) {
    case 0:
        if (index != 6) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xDC, 4, 6);
            fn_8009FEC0(1, 4, 6);
            fn_8009FEC0(0x6E, 4, 6);
        }
        e->objs[0] = obj0 = fn_800F47C8(-1, 0x40007, 0xDC, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
        if (row->mode != 0) {
            fn_800050EC(0, 0, 0);
            if (row->mode == 1) {
                fn_80004FF8(row->first[0], row->first[1], row->first[2], row->first[3], row->first[4], row->first[5]);
            } else {
                fn_80005078(row->first[0], row->first[1], row->first[2], row->first[3], row->first[4], row->first[5]);
            }
            GAME_WORDS->cameraTargetY1AF8 = fn_8019D610(player->value84, 4)->positionA0.y;
        }
        player->angle2EC = player->angle194 = row->angle3C;
        fn_800F93A4(player, 0x82, 0, 1, 0);
        FLAGS17C(player)->b24 = 0;
        FLAGS17C(player)->b22 = 0;
        FLAGS17C(player)->b23 = 1;
        FLAGS17C(player)->b21 = 0;
        FLAGS17C(player)->b19 = 0;
        FLAGS17C(player)->b20 = 1;
        FLAGS17C(obj0)->b27 = 0;
        lbl_803381B0->flagsA98 |= 0x100;
        e->timerA2 = 0;
        record->value18 = row->value38;
        if (GAME_WORDS->stageC8C == 0 && GAME_WORDS->areaC8D == 2) {
            fn_8009FEC0(0x48, 3, 6);
            fn_8009FEC0(0x49, 3, 6);
        }
        if (lbl_8024956C[GAME_WORDS->stageC8C] != -1) {
            fn_8012A478();
        }
        e->state92++;
        break;
    case 1:
        if (lbl_8024956C[GAME_WORDS->stageC8C] != -1) {
            if (fn_8012A4B0() == 0) {
                break;
            }
            fn_8012A368(lbl_8024956C[GAME_WORDS->stageC8C]);
        }
        e->state92++;
        break;
    case 2:
        record->value18 = row->value38;
        if (row->mode != 0) {
            fn_800050EC(0, 0, 0);
            if (row->mode == 1) {
                fn_80004FF8(row->first[0], row->first[1], row->first[2], row->first[3], row->first[4], row->first[5]);
            } else {
                fn_80005078(row->first[0], row->first[1], row->first[2], row->first[3], row->first[4], row->first[5]);
            }
            GAME_WORDS->cameraTargetY1AF8 = fn_8019D610(player->value84, 4)->positionA0.y;
        }
        if (++e->timerA2 > 5) {
            e->state92++;
        }
        break;
    case 3:
        if (row->mode != 0) {
            fn_800050EC(0, 0, 1);
            if (row->mode == 1) {
                fn_80004FF8(row->second[0], row->second[1], row->second[2], row->second[3], row->second[4], row->second[5]);
            } else {
                fn_80005078(row->second[0], row->second[1], row->second[2], row->second[3], row->second[4], row->second[5]);
            }
            GAME_WORDS->cameraTargetY1AF8 = fn_8019D610(player->value84, 4)->positionA0.y;
            lbl_803381B0->flagsA78 |= 0x8000000;
            lbl_803381B0->value1BFC = row->value34;
            lbl_803381B0->value1C00 = row->value34;
        }
        if (++e->timerA2 > 15) {
            e->state92++;
        }
        break;
    case 4:
        lbl_803381B0->flagsA98 &= ~0x100;
        e->objs[1] = 0;
        fn_8019C7CC(obj1);
        if (row->mode != 0) {
            fn_800050EC(0, 0, 1);
            if (row->mode == 1) {
                fn_80004FF8(row->second[0], row->second[1], row->second[2], row->second[3], row->second[4], row->second[5]);
            } else {
                fn_80005078(row->second[0], row->second[1], row->second[2], row->second[3], row->second[4], row->second[5]);
            }
            GAME_WORDS->cameraTargetY1AF8 = fn_8019D610(player->value84, 4)->positionA0.y;
            lbl_803381B0->flagsA78 |= 0x8000000;
            lbl_803381B0->value1BFC = row->value34;
            lbl_803381B0->value1C00 = row->value34;
        }
        fn_800F93A4(player, 0x87, 0, 0, 0);
        fn_800E348C(obj0, 0, 0, 0, 0);
        e->state92++;
        break;
    case 5:
        if (row->mode != 0) {
            GAME_WORDS->cameraTargetY1AF8 = fn_8019D610(player->value84, 4)->positionA0.y;
        }
        fn_800E36CC(obj0);
        if ((player->flags174 & 0x10000) && (obj0->flags174 & 0x10000)) {
            if (e->objs[1] == 0) {
                e->objs[1] = obj1 = fn_800F47C8(-1, 7, 1, 1, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, player->group794);
                if (obj1 != 0) {
                    if (fn_80192A6C() != 0) {
                        obj1->flags8C &= ~4;
                    }
                    obj1->alpha277 = 1;
                    obj1->flags8C |= 0x10;
                    fn_800EA618(&obj1->unk250, player, 4);
                }
            }
            e->timerA2 = 0;
            e->state92++;
        }
        break;
    case 6:
        if (++e->timerA2 > 15) {
            e->state92++;
        }
        break;
    case 7:
        obj1->alpha277 += 0x24;
        if (obj1->alpha277 > 0xDB) {
            e->timerA2 = 0;
            e->state92++;
        }
        break;
    case 8:
        if (++e->timerA2 > 5) {
            return 1;
        }
        break;
    }
    return 0;
}
