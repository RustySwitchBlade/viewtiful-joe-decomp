#include "game.h"

/* The parts of the game's work area used here. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xC8C - 0xA74];
    s8 modeC8C;
    u8 padC8D[0x5246C - 0xC8D];
    u8 value5246C;
} TaskGame;

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x10];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;

/* The object fn_800C5228 returns; only the fields used here are named. */
typedef struct {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x22C - 0x4C];
    u32 flags22C;
} Sprite;

#define GAME ((TaskGame *)lbl_803381B0)

extern PadState lbl_8026E940;
extern const GameVec3 lbl_80201724; /* (-100, -100, 0), defined in fn_800D94E0.c */
extern u8 lbl_80338194;
extern Sprite *lbl_80338198;
extern s16 lbl_8033819C;

void PADControlMotor(s32, u32);
void fn_800D88E4(void);
void fn_800D8B60(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E3330(s32 frames);
void fn_801209EC(void);
void fn_80120A2C(void);
void fn_80125EA4(void);
void fn_80125EE4(s32, s32);
s32 fn_80125F40(s32);
s32 fn_80129DC8(s32, s32);

/* Loops for ever and calls fn_800E3330(1) at the end of each pass. Button bit 0x1000 turns value5246C on and off; it is
   ignored until the fifth pass in a row with neither bit 0x08000000 of flagsA70 nor bit 0x400 of lbl_803381B4 set.
   Turning value5246C on puts the object lbl_80338198 at (256, 224), saves the value fn_80125F40 returns and passes a
   quarter of it to fn_80125EE4; turning it off moves the object away and passes the saved value back. A pass that turns
   it on or leaves it on skips fn_800D88E4 and fn_800D8B60, except while the button is ignored. */
void fn_800D868C(void)
{
    lbl_80338194 = 5;
    while (1) {
        if ((GAME->flagsA70 & 0x08000000) || (lbl_803381B4 & 0x400)) {
            lbl_80338194 = 5;
        } else if (lbl_80338194 != 0) {
            lbl_80338194--;
        }

        if (lbl_80338194 == 0 && !(GAME->flagsA70 & 0x08000000) && !(lbl_803381B4 & 0x400)) {
            if (lbl_8026E940.pressed & 0x1000) {
                if (GAME->value5246C == 0) {
                    GameVec3 position = {256.0f, 224.0f, 0.0f};

                    GAME->value5246C = 1;
                    if (lbl_80338198 != NULL) {
                        lbl_80338198->position = position;
                    }
                    lbl_8033819C = fn_80125F40(1);
                    fn_80125EE4(1, lbl_8033819C / 4);
                    fn_80125EA4();
                    fn_801209EC();
                    fn_800E28FC(1, 0, 0x80, 1, 0);
                    PADControlMotor(0, 0);
                    if (GAME->modeC8C == 0 || GAME->modeC8C == 3 || GAME->modeC8C == 4) {
                        fn_80129DC8(1, 0xE);
                    } else if (GAME->modeC8C == 6) {
                        fn_80129DC8(1, 8);
                    } else {
                        fn_80129DC8(1, 0);
                    }
                    goto wait;
                } else {
                    GameVec3 position = lbl_80201724;

                    if (lbl_80338198 != NULL) {
                        lbl_80338198->flags22C |= 0x40000;
                        lbl_80338198->position = position;
                    }
                    fn_800E28FC(1, 0xFF, 0, 1, 0);
                    fn_80125EE4(1, lbl_8033819C);
                    fn_80125EA4();
                    fn_80120A2C();
                    GAME->value5246C = 0;
                }
            } else if (GAME->value5246C != 0) {
                goto wait;
            }
        }
        fn_800D88E4();
        fn_800D8B60();
wait:
        fn_800E3330(1);
    }
}
