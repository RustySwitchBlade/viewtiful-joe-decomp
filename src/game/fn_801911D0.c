#include "game.h"

typedef struct StageCtl {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    s32 linkD8;
    u8 padDC[0x198 - 0xDC];
    s32 value198;
} StageCtl;

/* The entity as this function sees it; game_entity.h does not name vector1B4, flags2C4 and value2C8. */
typedef struct Actor {
    u8 pad0[0x64];
    f32 y64;
    u8 pad68[0x184 - 0x68];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    u8 pad1A8[0x1B4 - 0x1A8];
    GameVec3 vector1B4;
    u8 pad1C0[0x260 - 0x1C0];
    f32 value260;
    u8 pad264[0x2C4 - 0x264];
    u32 flags2C4;
    s16 value2C8;
    u8 pad2CA[0x2D4 - 0x2CA];
    f32 referenceY;
    u8 pad2D8[0x794 - 0x2D8];
    u8 group794;
} Actor;

/* Fields of Game that game.h does not name. */
typedef struct GameWords {
    Actor *actor0;
    u8 pad4[0xC8C - 0x4];
    u32 stageC8C;     /* stage << 24 | area << 16 */
    u8 padC90[0x1AF4 - 0xC90];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B10 - 0x1B0C];
    f32 angle1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0xDFF6 - 0x1B28];
    u8 flagDFF6;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_8009F65C(s32);
void fn_8009FC80(void);
void fn_8009FEC0(s16, s16, s32);
void fn_800E2A5C(s32);
f32 fn_800EA2D4(f32);
void fn_800EA618(s32, Actor *, s32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8);
void fn_800FE8D8(Actor *, s32, s32, s32, s32);
void fn_8018996C(Actor *, s32);
void fn_80191A18(f32 *, f32);

/* A sequence of four steps (state92) for lbl_802C6280. Returns 1 when it is over. */
s32 fn_801911D0(StageCtl *e, s32 unused) {
    Actor *actor = (Actor *)&lbl_802C6280;
    GameRecord2C *record = lbl_803381B0->records18;

    fn_8018996C(actor, 0);
    switch (e->state92) {
    case 0:
        lbl_803381B0->value52478 = 0.2f;
        lbl_803381B0->flagsA8C |= 0x08000000;
        actor->value2C8 = 5;
        GAME_WORDS->actor0->value2C8 = 5;
        actor->flags2C4 |= 0x40000;
        GAME_WORDS->actor0->flags2C4 |= 0x40000;
        lbl_803381B0->flagsA8C |= 0x02010000;
        record->value18 = 0.0f;
        if (lbl_803381B0->modeC8C != 3) {
            fn_800FE8D8(actor, 1, 0, 0, 0);
            actor->position184.y = actor->y64 = actor->vector1B4.y = actor->value260 = actor->referenceY;
        }
        e->linkD8 = fn_800F47C8(-1, 7, 2, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, actor->group794);
        if (e->linkD8 != 0) {
            fn_800EA618(e->linkD8 + 0x250, actor, 4);
        }
        e->timer9C = 0;
        e->state92++;
        break;
    case 1:
        e->timer9C++;
        if (e->timer9C > 9) {
            lbl_803381B0->flagsA80 |= 0x28400;
            if ((GAME_WORDS->stageC8C & 0xFFFF0000) == 0x05050000
                || (GAME_WORDS->stageC8C & 0xFFFF0000) == 0x03040000
                || (GAME_WORDS->stageC8C & 0xFFFF0000) == 0x06010000) {
                fn_8009FC80();
                fn_8009FEC0(5, 3, 6);
            }
            fn_8009F65C(1);
            fn_800E2A5C(e->value198);
            if (lbl_803381B0->modeC8C != 3) {
                fn_800050EC(0, 0, 0);
            } else {
                fn_800050EC(0, 0, 1);
            }
            fn_80003480();
            lbl_803381B0->value1BFC = 0.5f;
            lbl_803381B0->value1C00 = 0.3f;
            e->timer9C = 0;
            e->state92++;
        }
        break;
    case 2:
        lbl_803381B0->flagsA98 |= 0x40;
        GAME_WORDS->flagDFF6 = 1;
        lbl_803381B0->flagsA70 |= 0x800;
        e->timer9C = 0;
        e->timerA4 = 0.0f;
        e->state92++;
        break;
    case 3:
        fn_80191A18(&e->timerA4, 10.0f);
        fn_800050EC(0, 0, 1);
        GAME_WORDS->angle1B10 += 0.0366519131f;
        GAME_WORDS->angle1B10 = fn_800EA2D4(GAME_WORDS->angle1B10);
        if (GAME_WORDS->value1B24 > 0.0f) {
            GAME_WORDS->value1B24 -= 1.0f;
        }
        if (e->timer9C++ > 350) {
            lbl_803381B0->flagsA80 |= 0x02000000;
            lbl_803381B0->flagsA98 &= ~0x40;
            lbl_803381B0->value52478 = 1.0f;
            return 1;
        }
        break;
    }
    if (e->state92 > 1) {
        actor->position184.z = actor->vector1B4.z;
        actor->position184.x = actor->vector1B4.x;
        GAME_WORDS->cameraTarget1AF4 = actor->vector19C;
        GAME_WORDS->cameraTarget1AF4.y += 70.0f;
        GAME_WORDS->cameraPos1B00 = actor->vector19C;
        GAME_WORDS->cameraPos1B00.y += 80.0f;
    }
    return 0;
}
