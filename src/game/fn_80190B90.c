#include "game.h"

/* One 0x38-byte row per stage (Game+0xC8C). */
typedef struct Row24A2E4 {
    s16 node;     /* the model node whose position is used */
    s32 value4;
    s32 value8;
    u32 frames;   /* length of the last step */
    s32 value10;
    s32 value14;
    s32 value18;
    s32 value1C;
    s8 kind20;    /* 0: value18 and value1C go to fn_800E348C; otherwise to fn_800A42C4 */
    s32 value24;
    f32 value28;
    f32 value2C;
    f32 value30;
    f32 value34;
} Row24A2E4;

typedef struct StageCtl {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0x198 - 0x9E];
    s32 value198;
} StageCtl;

/* The word at 0xC8C of Game. game.h names only its first byte, modeC8C, read here as signed (stage). */
typedef struct GameWords {
    u8 pad0[0xC8C];
    union {
        u32 word;     /* stage << 24 | area << 16 */
        s8 stage;
    } stageC8C;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

typedef struct Overlay8248 {
    u32 flags;
    GameVec3 position;
} Overlay8248;

typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

extern Row24A2E4 lbl_8024A2E4[];
extern Overlay8248 *lbl_80338248;

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
GameEntity *fn_8009F844(s32);
void fn_8009FEC0(s16, s16, s32);
s32 fn_800A42C4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
s32 fn_801208B0(void *);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018A634(GameEntity *, s32);
void fn_801894D8(s32);
void fn_801920D0(s32, s32, s32);
void fn_801921D0(void);
s32 fn_80192A6C(void);
ModelNode *fn_8019D610(u32, s32);
void fn_8019D768(GameVec3, GameVec3 *);

/* A sequence of three steps (state92) for the entity fn_8009F844 finds for `type`, set up from the
   stage's row of lbl_8024A2E4. Returns 1 when it is over, or when there is no such entity. */
s32 fn_80190B90(StageCtl *e, s32 type, s32 flags) {
    GameEntity *obj = fn_8009F844(type);
    GameRecord2C *record = lbl_803381B0->records18;
    Row24A2E4 *row = &lbl_8024A2E4[GAME_WORDS->stageC8C.stage];
    GameVec3 pos;
    s32 id;

    if (type == 0xFF || obj == NULL) {
        return 1;
    }
    pos = fn_8019D610(obj->value84, row->node)->positionA0;
    switch (e->state92) {
    case 0:
        fn_8009FEC0(type, 3, 6);
        fn_8018A634(obj, 1);
        obj->flags8C |= 4;
        obj->flags8C &= ~0x40000;
        obj->flags7A8 |= 0x20;
        fn_801208B0(obj->handle7FC);
        obj->handle7FC = NULL;
        obj->angle194 = 0.0f;
        obj->transform.rotation.y = 0.0f;
        record->value18 = row->value34;
        fn_801894D8(0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(pos.x, pos.y, pos.z, row->value28, row->value2C, row->value30);
        if (row->kind20 != 0) {
            fn_800A42C4(obj, row->value18, row->value1C, 0x80, 0);
        } else {
            fn_800E348C(obj, row->value18, row->value1C, 0x80, 0);
        }
        lbl_803381B0->flagsA80 |= 0x020C8040;
        lbl_80338248->flags |= 1;
        fn_8019D768(pos, &lbl_80338248->position);
        lbl_803381B0->flagsA98 |= 0x100;
        lbl_803381B0->flagsA98 |= 0x20100000;
        fn_8012A1C0(0);
        fn_8012A478();
        e->timer9C = 0;
        e->state92++;
        break;
    case 1:
        e->timer9C++;
        if (e->timer9C == 5) {
            lbl_803381B0->flagsA80 |= 0x00C00000;
        }
        if (e->timer9C <= 20) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(pos.x, pos.y, pos.z, row->value28, row->value2C, row->value30);
        }
        lbl_80338248->flags |= 1;
        fn_8019D768(pos, &lbl_80338248->position);
        if (fn_8012A4B0() == 0) {
            return 0;
        }
        if (fn_8012A200(0) != 0) {
            if (row->value4 != 0) {
                id = row->value4;
                if ((GAME_WORDS->stageC8C.word & 0xFFFF0000) == 0x04020000) {
                    if (fn_80192A6C() == 1) {
                        id = 12;
                    }
                    if (fn_80192A6C() == 2) {
                        id = 13;
                    }
                    if (fn_80192A6C() == 3) {
                        id = 14;
                    }
                }
                fn_8012A0E4(0, id);
            }
            if (row->value8 != 0) {
                fn_8012A368(row->value8);
                fn_801920D0(row->value10, row->value14, 0);
            }
            e->timer9C = 0;
            e->state92++;
        }
        break;
    case 2:
        if (!(flags & 8) && e->timer9C == row->frames - 60) {
            e->value198 = fn_800E28FC(0x44000000, 0, -1, 0x40, 0);
        }
        if (e->timer9C++ >= row->frames) {
            obj->flags8C |= 0x40000;
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_803381B0->flagsA98 &= ~0x20000000;
            lbl_803381B0->flagsA98 |= 0x100000;
            lbl_803381B0->flagsA80 &= ~0x020C8040;
            fn_801921D0();
            obj->flags8C &= ~4;
            fn_800FE8D8(obj, 3, 0, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}
