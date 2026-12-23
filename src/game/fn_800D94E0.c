#include "game.h"

/* The fields of Game that the area loader uses. */
typedef struct StageGame {
    u8 pad0[0xD8];
    s8 stageD8;
    s8 areaD9;
    u8 padDA[0xE0 - 0xDA];
    u16 valueE0;
    u16 valueE2;
    u16 valueE4;
    u16 valueE6;
    u8 padE8[0xF4 - 0xE8];
    u32 flagsF4;
    u8 padF8[0x144 - 0xF8];
    u32 value144;
    u32 values148[1];
    u8 pad14C[0x158 - 0x14C];
    s8 stage158;
    s8 area159;
    s8 stage15A;
    s8 area15B;
    u8 pad15C;
    s8 value15D;
    s8 value15E;
    u8 pad15F[0x164 - 0x15F];
    u8 buffer164[0x208];
    u8 buffer36C[0x208];
    u32 flags574;
    u8 pad578[0x57C - 0x578];
    s8 value57C;
    u8 pad57D[0x580 - 0x57D];
    u32 value580;
    u32 value584;
    u8 pad588[0x594 - 0x588];
    u32 value594;
    u32 value598;
    u32 value59C;
    u32 value5A0;
    u8 pad5A4[0xA48 - 0x5A4];
    u32 valueA48;
    u32 valueA4C;
    u8 padA50[0xA70 - 0xA50];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xAF0 - 0xA84];
    u32 valuesAF0[1];
    u8 padAF4[0xC8C - 0xAF4];
    s8 stageC8C;
    s8 areaC8D;
    u8 padC8E[0x1DD0 - 0xC8E];
    u8 color1DD0[4];
    u8 pad1DD4[0x4E10C - 0x1DD4];
    s32 value4E10C;
    s32 value4E110;
    s32 value4E114;
    s32 value4E118;
    s32 value4E11C;
    s32 value4E120;
    s32 values4E124[21];
    u8 pad4E178[0x4E1BC - 0x4E178];
    f32 matrix4E1BC[3][4];
    u8 pad4E1EC[0x52428 - 0x4E1EC];
    f32 value52428;
    s32 value5242C;
    u8 pad52430[0x5244E - 0x52430];
    u8 value5244E;
    u8 pad5244F[0x52452 - 0x5244F];
    u8 value52452;
    u8 value52453;
} StageGame;

typedef struct StagePlayer {
    u8 pad0[0x112A];
    s16 value112A;
} StagePlayer;

#define GAME ((StageGame *)lbl_803381B0)
#define PLAYER ((StagePlayer *)&lbl_802C6280)

extern GameEntity lbl_802C6280;
extern void *lbl_80338198;

/* The position passed to fn_800C5228; fn_800D868C loads the same constant by name. */
const GameVec3 lbl_80201724 __attribute__((section(".rodata"))) = {-100.0f, -100.0f, 0.0f};

s32 memset();
void PADControlMotor(s32, u32);
void PSMTXIdentity(void *);
s32 fn_800D9354(void);
void fn_800D9AB4(void);
void fn_800DA2FC(s32);
void fn_800D9B70(void);
void fn_800E2328(void);
s32 fn_8019CB30(void);
void fn_800E0E7C(s32);
void fn_800E1090(void);
void fn_800E1384(void);
void fn_800E13E0(void);
void fn_8000BD5C(void);
void fn_800E1528(void);
void fn_800E165C(void);
void fn_800E1660(void);
void fn_800E1664(void);
void fn_800E2E40(void);
void fn_801A8DE0(void);
void fn_8011B954(void);
void fn_800E06F8(void);
void fn_800D7E1C(void);
void fn_80118124(void);
void fn_8010D1BC(void);
void fn_8010D1C0(void);
void *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_800F9C20(void *, s32);
void fn_800035B0(void);
void fn_800D8D60(s32);
void fn_801181B4(void);

/* Loads the stage and area in stage158/area159: clears the game's work memory, runs the
   load and setup functions in turn, then sets valueE0, valueE4 and the player's value112A by mode. mode is 1
   when the stage changes, else 2 when flag 0x8000 of flagsA70 was set, else 0. */
void fn_800D94E0(void)
{
    s16 saved;
    s32 mode;
    u8 *first;
    u8 *second;
    s16 i;

    /* Matching aid: the one-pass loop raises the use counts of first and second, which
       decides the registers they get. */
    do {
        saved = 0;
        mode = 0;
        first = GAME->buffer164;
        second = GAME->buffer36C;
        GAME->flagsF4 |= 7;
        GAME->flagsF4 &= 0x7FFFFFFF;
        GAME->value5242C = 0;
        PADControlMotor(0, 0);
    } while (0);
    if (GAME->flagsA70 & 0x8000) {
        mode = 2;
    } else {
        saved = PLAYER->value112A;
    }
    if (GAME->stageC8C != GAME->stage158) {
        mode = 1;
    }
    memset(first, 0, 0x208);
    memset(second, 0, 0x208);
    if (GAME->stageC8C != GAME->stage158 || GAME->areaC8D != GAME->area159) {
        GAME->value57C = -1;
        GAME->valuesAF0[0] = 0;
        GAME->values148[0] = 0;
        GAME->value144 = 0;
        if (GAME->stageC8C != -1) {
            if (GAME->stage158 != 8) {
                if ((GAME->flagsA70 & 0x20000) || (GAME->flags574 & 0x10000)) {
                    GAME->flagsA70 &= ~0x20000;
                    GAME->flags574 &= ~0x10000;
                } else if (fn_800D9354()) {
                    GAME->stage15A = GAME->stage158;
                    GAME->area15B = GAME->area159;
                    GAME->stage158 = 8;
                    GAME->area159 = 0;
                } else {
                    GAME->stage15A = GAME->stage158;
                    GAME->area15B = GAME->area159;
                }
            } else if (GAME->area159 == -1) {
                GAME->stage158 = GAME->stage15A;
                GAME->area159 = GAME->area15B;
            }
        }
    }
    if (GAME->value15E != GAME->value15D) {
        if (GAME->value59C != 0) {
            GAME->value580 = GAME->value59C;
            GAME->value584 = GAME->value5A0;
        }
        GAME->value59C = 0;
        GAME->value5A0 = 0;
        GAME->value594 = 0;
        GAME->value598 = 0;
        GAME->valueA48 = 0;
        GAME->valueA4C = 0;
    }
    if (GAME->stageC8C != GAME->stage158) {
        fn_800D9AB4();
        fn_800DA2FC(GAME->stage158);
    }
    if (GAME->areaC8D != GAME->area159 && GAME->valueA48 != 0) {
        GAME->value580 = GAME->valueA48;
        GAME->value584 = GAME->valueA4C;
        GAME->valueA48 = 0;
        GAME->valueA4C = 0;
    }
    fn_800D9B70();
    GAME->stageC8C = GAME->stage158;
    GAME->areaC8D = GAME->area159;
    GAME->value52453 = 1;
    GAME->value52452 = 0;
    GAME->value5244E = 0;
    PSMTXIdentity(GAME->matrix4E1BC);
    GAME->color1DD0[0] = 0x80;
    GAME->color1DD0[1] = 0x80;
    GAME->color1DD0[2] = 0x80;
    GAME->color1DD0[3] = 0x80;
    GAME->value52428 = 1.0f;
    fn_800E2328();
    GAME->value4E10C = fn_8019CB30();
    GAME->value4E110 = fn_8019CB30();
    GAME->value4E114 = fn_8019CB30();
    GAME->value4E118 = fn_8019CB30();
    GAME->value4E11C = fn_8019CB30();
    GAME->value4E120 = fn_8019CB30();
    for (i = 0; i <= 20; i++) {
        GAME->values4E124[i] = fn_8019CB30();
    }
    fn_800E0E7C(0);
    fn_800E1090();
    fn_800E1384();
    fn_800E13E0();
    fn_8000BD5C();
    fn_800E1528();
    fn_800E165C();
    fn_800E1660();
    fn_800E1664();
    fn_800E2E40();
    fn_801A8DE0();
    fn_8011B954();
    fn_800E06F8();
    fn_800D7E1C();
    fn_80118124();
    fn_8010D1BC();
    fn_8010D1C0();
    {
        GameVec3 position = lbl_80201724;
        lbl_80338198 = fn_800C5228(0x1E9, 0, &position, 1);
    }
    switch (mode) {
    case 1:
        if (lbl_803381B4 & 0x800000) {
            lbl_803381B4 &= ~0x800000;
        } else {
            GAME->valueE4 = GAME->valueE6;
        }
        /* fall through */
    case 0:
        fn_800F9C20(PLAYER, 0);
        GAME->valueE0 = GAME->valueE2;
        PLAYER->value112A = saved;
        break;
    case 2:
        for (i = 0; i < 1; i++) {
            GAME->valuesAF0[i] = GAME->values148[i];
        }
        GAME->flagsA70 |= 0x8000;
        GAME->flagsA70 |= 0x8000000;
        GAME->flagsA80 |= 0xC000;
        GAME->flagsA80 |= 0xF0000;
        GAME->valueE4 = GAME->valueE6;
        GAME->valueE0 = GAME->valueE2;
        break;
    }
    fn_800035B0();
    fn_800D8D60(1);
    fn_800035B0();
    fn_801181B4();
    {
        u32 *flags = &lbl_803381B4; /* Matching aid: the original takes the flag word's address first. */
        *flags &= ~0x400;
    }
    GAME->stageD8 = GAME->stageC8C;
    GAME->areaD9 = GAME->areaC8D;
}
