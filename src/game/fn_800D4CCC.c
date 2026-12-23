#include "game.h"
#include "game_math.h"

/* A three-digit number display: splits a value into digits and spawns an icon for each. */

typedef struct DigitIconOwner {
    s32 flags0; /* 0x114 */
    u8 pad4[0x18 - 0x4];
    GameVec3 position; /* 0x12C */
    u8 pad24[0x26 - 0x24];
    u16 digit;
    u8 pad28[0x2A - 0x28];
    s16 delay;
    u16 group;
    u8 pad2E[0x34 - 0x2E];
    f32 targetX;
} DigitIconOwner;

typedef struct DigitIcon {
    u8 pad0[0x58];
    f32 value58;
    u8 pad5C[0x98 - 0x5C];
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 modeA5;
    u8 padA6;
    u8 stateA7;
    u8 padA8[0x114 - 0xA8];
    DigitIconOwner owner;
} DigitIcon;

typedef struct DigitDisplay {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93;
    u8 value94;
    u8 mode95;
    u8 pad96[0x98 - 0x96];
    u16 group98;
    u8 pad9A[0x9C - 0x9A];
    s16 hundreds;
    s16 tens;
    s16 ones;
    u8 padA2[0xA4 - 0xA2];
    f32 timerA4;
    u8 padA8[0xB4 - 0xA8];
    s16 valueB4;
    u8 padB6[0xB8 - 0xB6];
    s32 valueB8;
    u32 flagsBC;
    DigitIcon *icons[3];
    u8 padCC[0xD6 - 0xCC];
    s16 values[5]; /* indexed by difficulty; length unknown */
} DigitDisplay;

typedef struct {
    u8 pad0[0xF1];
    s8 difficulty;
    u8 padF2[0xA70 - 0xF2];
    u32 flagsA70;
    u8 padA74[0xB00 - 0xA74];
    DigitDisplay objectB00; /* only flags8C is read here */
    u8 padBE0[0xC54 - 0xBE0];
    f32 timerC54;
} DigitGame;
#define GAME ((DigitGame *)lbl_803381B0)

DigitIcon *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_800D40CC(DigitDisplay *e);
void fn_800D4948(DigitDisplay *e);
void fn_800D4F44(DigitDisplay *e);
void fn_800D53EC(DigitDisplay *e);
void fn_800D75D4(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A5C(s32);
s32 fn_80129D10(s32, s32);

/* Steps the display through its states; the last one compares its value with the game's timer. */
void fn_800D4CCC(DigitDisplay *e)
{
    DigitDisplay *target = &GAME->objectB00;

    if (GAME->flagsA70 & 0x8000) {
        return;
    }
    switch (e->state91) {
    case 0:
        if (e->mode95 != 1) {
            e->valueB8 = fn_800E28FC(0x4000000, 0, 0xA0, 5, 0);
            e->timerA4 = 5.0f;
            e->state91++;
        } else {
            e->state91 = 2;
        }
        break;
    case 1:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            e->state91 = 2;
        }
        break;
    case 2:
        fn_800D4F44(e);
        break;
    case 3:
        if (e->mode95 != 1) {
            e->timerA4 = 30.0f;
            e->state91++;
        } else {
            e->state91 = 6;
        }
        break;
    case 4:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            e->timerA4 = 95.0f;
            fn_800D40CC(e);
            e->state91++;
        }
        break;
    case 5:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            fn_800E2A5C(e->valueB8);
            fn_800E28FC(0x14000000, 0xA0, 0, 20, 0);
            e->state91++;
        }
        break;
    case 6:
        GAME->timerC54 = e->values[GAME->difficulty] * 60;
        e->state91++;
        break;
    case 7:
        if (e->valueB4 > (s16)(GAME->timerC54 / 60.0f)) {
            fn_800D75D4(e->value94);
            if (e->valueB4 <= 10) {
                fn_80129D10(0, 0xAC);
            }
        }
        fn_800D53EC(e);
        if ((target->flags8C & 3) == 3) {
            e->state90 = 2;
        }
        break;
    }
}

void fn_800D4F44(DigitDisplay *e)
{
    GameVec3 hundredsPos = { -100.0f, 232.0f, 0.0f };
    GameVec3 tensPos = { -52.0f, 232.0f, 0.0f };
    GameVec3 onesPos = { -4.0f, 232.0f, 0.0f };
    GameVec3 target = { 370.0f, 420.0f, 0.0f };
    DigitIcon *icon;

    switch (e->state92) {
    case 0:
        fn_800D4948(e);
        e->hundreds = e->values[GAME->difficulty] % 1000 / 100;
        e->tens = e->values[GAME->difficulty] % 100 / 10;
        e->ones = e->values[GAME->difficulty] % 10;
        e->valueB4 = e->values[GAME->difficulty];
        icon = fn_800C5228(e->hundreds + 0x69, 0x31, &hundredsPos, 8);
        if (icon != NULL) {
            DigitIconOwner *owner = &icon->owner;

            owner->group = e->group98;
            icon->modeA5 = 3;
            icon->value98 = 2.0f;
            owner->digit = e->hundreds;
            owner->delay = 6;
            icon->value58 = 15.0f;
            e->icons[0] = icon;
            owner->targetX = 312.0f;
            owner->position = target;
            owner->position.x += 56.0f;
            e->icons[0] = icon;
        }
        icon = fn_800C5228(e->tens + 0x69, 0x1C, &tensPos, 7);
        if (icon != NULL) {
            DigitIconOwner *owner = &icon->owner;

            owner->group = e->group98;
            icon->modeA5 = 3;
            icon->value98 = 2.0f;
            owner->digit = e->tens;
            owner->delay = 3;
            icon->value58 = 15.0f;
            e->icons[0] = icon;
            owner->targetX = 360.0f;
            owner->position = target;
            owner->position.x += 80.0f;
            e->icons[1] = icon;
        }
        icon = fn_800C5228(e->ones + 0x69, 0x1D, &onesPos, 6);
        if (icon != NULL) {
            DigitIconOwner *owner = &icon->owner;

            owner->group = e->group98;
            owner->digit = e->ones;
            icon->value98 = 2.0f;
            icon->modeA5 = 3;
            owner->delay = 0;
            icon->value58 = 15.0f;
            e->icons[1] = icon;
            owner->targetX = 408.0f;
            owner->position = target;
            owner->position.x += 104.0f;
            e->icons[2] = icon;
        }
        e->state92++;
        e->flagsBC |= 1;
        break;
    case 1:
        e->valueB4 = e->values[GAME->difficulty];
        e->hundreds = e->values[GAME->difficulty] % 1000 / 100;
        e->tens = e->values[GAME->difficulty] % 100 / 10;
        e->ones = e->values[GAME->difficulty] % 10;
        e->state92++;
        e->state91++;
        break;
    }
}

/* Updates the display: each digit that changed gets a new icon. */
void fn_800D53EC(DigitDisplay *e)
{
    GameVec3 pos = { 426.0f, 420.0f, 0.0f };
    DigitIcon *icon;
    s16 hundreds;
    s16 tens;
    s16 ones;

    hundreds = e->valueB4 % 1000 / 100;
    if (e->hundreds != hundreds) {
        e->hundreds = hundreds;
        icon = fn_800C5228(hundreds + 0x69, 0x31, &pos, 8);
        if (icon != NULL) {
            DigitIconOwner *owner = &icon->owner;

            owner->group = e->group98;
            icon->stateA7 = 0;
            icon->modeA5 = 5;
            owner->digit = e->hundreds;
            owner->position = pos;
            e->icons[0] = icon;
        }
    }
    pos.x += 24.0f;
    tens = e->valueB4 % 100 / 10;
    if (e->tens != tens) {
        e->tens = tens;
        icon = fn_800C5228(tens + 0x69, 0x1C, &pos, 7);
        if (icon != NULL) {
            DigitIconOwner *owner = &icon->owner;

            owner->group = e->group98;
            icon->stateA7 = 0;
            icon->modeA5 = 5;
            owner->digit = e->tens;
            owner->position = pos;
            e->icons[1] = icon;
        }
    }
    pos.x += 24.0f;
    ones = e->valueB4 % 10;
    if (e->ones != ones) {
        e->ones = ones;
        icon = fn_800C5228(ones + 0x69, 0x1D, &pos, 6);
        if (icon != NULL) {
            DigitIconOwner *owner = &icon->owner;

            owner->group = e->group98;
            icon->stateA7 = 0;
            icon->modeA5 = 5;
            owner->digit = e->ones;
            owner->position = pos;
            e->icons[2] = icon;
        }
    }
}
