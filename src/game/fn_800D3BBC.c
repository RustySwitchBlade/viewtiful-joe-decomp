#include "game.h"
#include "game_entity.h"

/* A number display: a state machine that spawns an icon for each of two digits, counts up to the value
   for the current difficulty and replaces an icon each time its digit changes. */

/* The icon's data at 0x114, as the digit icons use it. */
typedef struct DigitIconData {
    s32 flags0;
    u8 pad4[0x18 - 0x4];
    GameVec3 position;
    u8 pad24[0x26 - 0x24];
    u16 digit;
    u8 pad28[0x2A - 0x28];
    s16 delay;
    u16 group;
    u8 pad2E[0x34 - 0x2E];
    f32 targetX;
} DigitIconData;

/* The same data, as the icons of fn_800D40CC use it. */
typedef struct RowIconData {
    u8 pad0[0x18];
    GameVec3 position;
    u8 pad24[0x34 - 0x24];
    s16 value34;
    s16 value36;
    u8 pad38[0x3A - 0x38];
    s16 value3A;
} RowIconData;

typedef struct Icon {
    u8 pad0[0x40];
    GameVec3 position40;
    u8 pad4C[0x58 - 0x4C];
    f32 value58;
    u8 pad5C[0x7C - 0x5C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 modeA5;
    u8 valueA6;
    u8 valueA7;
    u8 padA8[0xB0 - 0xA8];
    f32 valueB0;
    u8 padB4[0x114 - 0xB4];
    union {
        DigitIconData digit;
        RowIconData row;
    } data;
    u8 pad150[0x222 - 0x150];
    u16 id222;
    u16 id224;
    u8 pad226[0x230 - 0x226];
    GameVec3 vector230;
    u8 pad23C[0x388 - 0x23C];
} Icon;

/* The object at Game+0xB00 has the same shape. */
typedef struct DigitDisplay {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93;
    u8 kind94;
    u8 state95;
    u8 pad96[0x98 - 0x96];
    u16 group98;
    u8 pad9A[0x9C - 0x9A];
    s16 tens;
    s16 ones;
    s16 countA0;
    u8 padA2[0xA4 - 0xA2];
    f32 timerA4;
    u8 padA8[0xB4 - 0xA8];
    s16 valueB4;
    s16 valueB6;
    s32 fade;
    u32 flagsBC;
    Icon *icons[3];
    u8 padCC[0xD6 - 0xCC];
    s16 values[4]; /* indexed by difficulty */
    u16 valueDE;
    u8 padE0[0xE2 - 0xE0];
    u16 bitE2; /* index into the game's bitsAB0 */
} DigitDisplay;

typedef struct {
    u8 pad0[0xF1];
    s8 difficulty;
    u8 padF2[0xA70 - 0xF2];
    u32 flagsA70;
    u8 padA74[0xAB0 - 0xA74];
    u32 bitsAB0[(0xB00 - 0xAB0) / 4]; /* bit 0 is the top bit of the first word */
    DigitDisplay displayB00;
} GameBits;

#define GAME ((GameBits *)lbl_803381B0)
#define DIFFICULTY (GAME->difficulty)
#define BIT_TEST(array, n) ((array)[(n) >> 5] & (0x80000000 >> ((n) & 0x1F)))

void fn_800D3E98(DigitDisplay *e);
void fn_800D40CC(DigitDisplay *e);
void fn_800D430C(DigitDisplay *e);
void fn_800D4948(DigitDisplay *e);
Icon *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_800D75D4(s32);
s32 fn_800E28FC(s32 color, s32 from, s32 to, s32 frames, s32 arg4);
void fn_800E2A5C(s32);
void fn_8019CAC0(void *);

/* Runs the display's state machine (state91) unless bit 0x8000 of the game's flagsA70 is set. */
void fn_800D3BBC(DigitDisplay *e)
{
    GameEntity *player = &lbl_802C6280;
    DigitDisplay *target = &GAME->displayB00;

    if (GAME->flagsA70 & 0x8000) {
        return;
    }
    switch (e->state91) {
    case 0:
        if (e->state95 == 0) {
            if (e->valueB6 == 0) {
                e->fade = fn_800E28FC(0x24000000, 0, 0x80, 5, 0);
            } else {
                e->fade = fn_800E28FC(0x24000000, 0, 0x40, 5, 0);
            }
            e->timerA4 = 5.0f;
            e->state91++;
        } else {
            e->state91 = 2;
        }
        break;
    case 1:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            if (player->targetFA8 != NULL && e->kind94 == 0xB) {
                e->state91 = 4;
                e->flagsBC |= 4;
            } else {
                e->state91 = 2;
            }
        }
        break;
    case 2:
        fn_800D430C(e);
        break;
    case 3:
        if (e->state95 == 0) {
            e->state91++;
            e->timerA4 = 30.0f;
        } else {
            e->state91 = 6;
            e->flagsBC |= 1;
        }
        break;
    case 4:
        e->flagsBC |= 1;
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            e->timerA4 = 95.0f;
            fn_800D40CC(e);
            e->state91++;
        }
        if (!(e->flagsBC & 4)) {
            fn_800D3E98(e);
        }
        break;
    case 5:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            fn_800E2A5C(e->fade);
            if (e->valueB6 == 0) {
                fn_800E28FC(0x14000000, 0x80, 0, 0x14, 0);
            } else {
                fn_800E28FC(0x14000000, 0x40, 0, 0x14, 0);
            }
            e->state91++;
        }
        if (!(e->flagsBC & 4)) {
            fn_800D3E98(e);
        }
        break;
    case 6:
        if (!(e->flagsBC & 4)) {
            fn_800D3E98(e);
        }
        if ((target->flags8C & 3) == 3) {
            e->state90 = 2;
        }
        break;
    }
    if ((e->flagsBC & 1) && e->valueDE == 0xE && BIT_TEST(GAME->bitsAB0, e->bitE2)) {
        fn_800D75D4(0xE);
    }
}

/* Recomputes the two digits and replaces the icon of each one that changed. */
void fn_800D3E98(DigitDisplay *e)
{
    Icon *icon;
    Icon *next;

    if (e->ones != e->valueB4 % 10) {
        icon = e->icons[1];
        e->ones = e->valueB4 % 10;
        next = fn_800C5228(e->ones + 0x69, 0x1D, &icon->position40, 6);
        if (next != NULL) {
            DigitIconData *data = &next->data.digit;

            *next = *icon;
            next->id222 = e->ones + 0x69;
            next->id224 = e->ones + 0x69;
            next->valueA7 = 0;
            data->digit = e->ones;
            e->icons[1] = next;
        }
    }
    e->ones = e->valueB4 % 10;
    if (e->tens != e->valueB4 / 10) {
        icon = e->icons[0];
        e->tens = e->valueB4 / 10;
        next = fn_800C5228(e->tens + 0x69, 0x1C, &icon->position40, 7);
        if (next != NULL) {
            DigitIconData *data = &next->data.digit;

            *next = *icon;
            next->id222 = e->tens + 0x69;
            next->id224 = e->tens + 0x69;
            next->valueA7 = 0;
            data->digit = e->tens;
            e->icons[0] = next;
        }
    }
    e->tens = e->valueB4 / 10;
}

/* Spawns an icon for each id of a 14-entry list (-1: none); the last seven use a second position. */
void fn_800D40CC(DigitDisplay *e)
{
    GameVec3 position = { -80.0f, -32.0f, 0.0f };
    s32 ids[14] = { 0xC0, 0xC1, 0xBD, 0xB5, -1, 0xBA, 0xB7, 0xBB, 0xB7, 0xB, -1, 0xB6, 0xB5, 0xB9 };
    s32 i;

    for (i = 0; i < 14; i++) {
        Icon *icon;

        if (ids[i] == -1) {
            continue;
        }
        if (i == 7) {
            position.y += 96.0f;
            position.x -= 224.0f;
        }
        icon = fn_800C5228(ids[i], 0x2A, &position, 0xF);
        if (icon != NULL) {
            RowIconData *data = &icon->data.row;
            f32 offset;

            icon->value98 = 1.4f;
            offset = 160.0f - i * 3.2f;
            icon->vector230.x += offset;
            icon->vector230.y += offset;
            data->value3A = i * 2;
            data->value36 = 28 - i;
            data->value34 = 12;
            data->position.x = i * 3.64f + 11.0f;
            data->position.y = 13.52f;
            icon->value7C = 4096.0f;
            if (i == 0) {
                icon->valueA7 = 1;
            }
            icon->valueB0 = 0.0f;
        }
    }
}

/* Counts up to the value for the current difficulty (state92). */
void fn_800D430C(DigitDisplay *e)
{
    GameVec3 tensPos = { -100.0f, 232.0f, 0.0f };
    GameVec3 onesPos = { -52.0f, 232.0f, 0.0f };
    GameVec3 target = { 370.0f, 420.0f, 0.0f };
    Icon *icon = NULL; /* start value never read, nor is next's; the original clears both here too */
    Icon *next = NULL;
    s32 tensChanged = 0;

    switch (e->state92) {
    case 0:
        fn_800D4948(e);
        e->tens = 0;
        e->ones = 0;
        e->countA0 = 0;
        e->valueB4 = 0;
        icon = fn_800C5228(0x69, 0x1C, &tensPos, 7);
        if (icon != NULL) {
            DigitIconData *data = &icon->data.digit;

            data->group = e->group98;
            icon->modeA5 = 3;
            icon->value98 = 2.0f;
            data->digit = e->tens;
            data->delay = 5;
            icon->value58 = 15.0f;
            e->icons[0] = icon;
            data->targetX = 312.0f;
            data->position = target;
            data->position.x += 56.0f;
        }
        icon = fn_800C5228(e->ones + 0x69, 0x1C, &onesPos, 6);
        if (icon != NULL) {
            DigitIconData *data = &icon->data.digit;

            data->group = e->group98;
            data->digit = e->ones;
            icon->value98 = 2.0f;
            icon->modeA5 = 3;
            data->delay = 0;
            icon->value58 = 15.0f;
            e->icons[1] = icon;
            data->targetX = 360.0f;
            data->position = target;
            data->position.x += 80.0f;
        }
        e->state92++;
        break;
    case 1: {
        DigitIconData *data;

        icon = e->icons[1];
        data = &icon->data.digit;
        if (icon->valueA6 > 2) {
            e->countA0++;
            if (!(e->countA0 & 1)) {
                e->valueB4++;
                e->ones = e->valueB4 % 10;
                if (e->tens != e->valueB4 / 10) {
                    e->tens = e->valueB4 / 10;
                    tensChanged = 1;
                }
                next = fn_800C5228(e->ones + 0x69, 0x1D, &icon->position40, 6);
                if (next != NULL) {
                    DigitIconData *nextData = &next->data.digit;

                    *nextData = *data;
                    nextData->digit = e->ones;
                    next->value98 = 2.0f;
                    next->value58 = icon->value58;
                    next->modeA5 = 3;
                    e->icons[1] = next;
                    next->position40 = icon->position40;
                    next->valueA6 = icon->valueA6;
                    fn_8019CAC0(icon);
                }
            }
        }
        if (tensChanged) {
            icon = e->icons[0];
            data = &icon->data.digit;
            next = fn_800C5228(e->tens + 0x69, 0x1C, &icon->position40, 7);
            if (next != NULL) {
                DigitIconData *nextData = &next->data.digit;

                *nextData = *data;
                nextData->digit = e->tens;
                next->value98 = 2.0f;
                next->value58 = icon->value58;
                next->modeA5 = 3;
                e->icons[0] = next;
                next->position40 = icon->position40;
                next->valueA6 = icon->valueA6;
                fn_8019CAC0(icon);
            }
        }
        if (e->valueB4 >= e->values[DIFFICULTY]) {
            e->state92++;
            e->valueB4 = e->values[DIFFICULTY];
        }
        break;
    }
    case 2:
        e->flagsBC |= 1;
        e->valueB4 = e->values[DIFFICULTY];
        e->tens = e->values[DIFFICULTY] / 10;
        e->ones = e->values[DIFFICULTY] % 10;
        e->state91++;
        break;
    }
}

/* The icon id for a kind; 0 when it has none. */
s32 fn_800D4840(u32 kind)
{
    s32 result = 0;

    switch (kind) {
    case 0x1:
        result = 0x62;
        break;
    case 0x2:
        result = 0x63;
        break;
    case 0x3:
        result = 0x64;
        break;
    case 0x1E:
        result = 0x65;
        break;
    case 0x1F:
        result = 0x66;
        break;
    case 0x5:
        result = 0x67;
        break;
    case 0xB:
        result = 0x2;
        break;
    case 0xD:
        result = 0x2;
        break;
    case 0xE:
        result = 0x2;
        break;
    case 0xF:
        result = 0x3;
        break;
    case 0xC:
        result = 0x1;
        break;
    case 0x10:
        result = 0x207;
        break;
    case 0x11:
        result = 0x63;
        break;
    case 0x12:
        result = 0x63;
        break;
    case 0x13:
        result = 0x63;
        break;
    }
    return result;
}

/* Spawns the two icons that precede the digits. */
void fn_800D4948(DigitDisplay *e)
{
    GameVec3 kindPos = { -260.0f, 224.0f, 0.0f };
    GameVec3 secondPos = { -148.0f, 240.0f, 0.0f };
    GameVec3 target = { 370.0f, 420.0f, 0.0f };
    Icon *icon;

    icon = fn_800C5228((u16)fn_800D4840(e->kind94), 0x1B, &kindPos, 0xB);
    if (icon != NULL) {
        DigitIconData *data = &icon->data.digit;

        data->group = e->group98;
        icon->value98 = 2.0f;
        icon->modeA5 = 3;
        data->delay = 15;
        icon->value58 = 15.0f;
        data->targetX = 200.0f;
        data->position = target;
    }
    icon = fn_800C5228(0x68, 0x1B, &secondPos, 0xA);
    if (icon != NULL) {
        DigitIconData *data = &icon->data.digit;

        data->group = e->group98;
        icon->value98 = 2.0f;
        icon->modeA5 = 3;
        data->delay = 10;
        icon->value58 = 15.0f;
        data->targetX = 264.0f;
        data->position = target;
        data->position.x += 32.0f;
    }
}
