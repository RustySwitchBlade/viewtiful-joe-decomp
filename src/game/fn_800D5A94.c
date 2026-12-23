#include "game.h"
#include "game_math.h"

typedef struct RowIconOwner {
    u8 pad0[0x14]; /* 0x114 */
    f32 value14;
    GameVec3 value18;
    u8 pad24[0x34 - 0x24];
    s16 value34;
    s16 value36;
    u8 pad38[0x3A - 0x38];
    s16 value3A;
} RowIconOwner;

typedef struct RowIcon {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 modeA5;
    u8 padA6[0xA8 - 0xA6];
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    f32 valueB4;
    u8 padB8[0xCA - 0xB8];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    RowIconOwner owner;
    u8 pad150[0x230 - 0x150];
    f32 value230;
    f32 value234;
} RowIcon;

RowIcon *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
f32 fn_8019D6A4(void);

/* Spawns a row of nine icons, left to right; the spacing is narrower on either side of id 0xB6. The outer loop
   runs once, so its else branch, which would place a row from otherPos, is never taken; the original has it too. */
void fn_800D5A94(void)
{
    GameVec3 firstPos = { 0.0f, 224.0f, 0.0f };
    GameVec3 otherPos = { 96.0f, 240.0f, 0.0f };
    s32 ids[9] = { 0xBB, 0xB6, 0xB8, 0xB6, 0xBD, 0xBE, 0x17, 0xB2, 0xB9 };
    RowIcon *icon;
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 9; j++) {
            if (i == 0) {
                firstPos.x += 56.0f;
                if (ids[j] == 0xB6) {
                    firstPos.x -= 12.0f;
                }
                if (j != 0 && ids[j - 1] == 0xB6) {
                    firstPos.x -= 12.0f;
                }
                icon = fn_800C5228(ids[j], 0x2A, &firstPos, (u16)(0x15 - j));
            } else {
                otherPos.x += 48.0f;
                icon = fn_800C5228(ids[j], 0x2A, &otherPos, (u16)(0x15 - j));
            }
            if (icon != NULL) {
                RowIconOwner *owner = &icon->owner;

                icon->value98 = 6.0f;
                owner->value14 = 2.0f;
                owner->value34 = 10;
                owner->value36 = j * 2 + 0x14;
                owner->value3A = 0;
                owner->value18.x = 0.0f;
                owner->value18.y = 13.0f;
                owner->value18.z = -156.125f;
                icon->modeA5 = 3;
                icon->flagsD0 |= 0x4000;
                if (i == 0 && j == 0) {
                    icon->valueCA = 1;
                }
                icon->valueB4 = 1.0f;
                icon->valueB0 = 1.0f;
                icon->valueA8 = 1.0f;
            }
        }
    }
}

/* Spawns a row of eight icons, left to right; the spacing is narrower on either side of id 0xB6 and is adjusted for the
 * fifth to seventh icons. value36 and value3A of each icon are random. */
void fn_800D5D38(void)
{
    GameVec3 pos = { 0.0f, 224.0f, 0.0f };
    s32 ids[9] = { 0xB5, 0xB6, 0xBC, 0x17, 0xB7, 0xBF, 0x17, 0xB, 0xB9 };
    GameVec3 offset = { 48.0f, 0.0f, 0.0f };
    RowIcon *icon;
    s32 i;

    for (i = 0; i < 8; i++) {
        pos.x += 56.0f;
        if (ids[i] == 0xB6) {
            pos.x -= 12.0f;
        }
        if (i != 0 && ids[i - 1] == 0xB6) {
            pos.x -= 12.0f;
        }
        if (i == 4) {
            pos.x += 35.0f;
        }
        if (i == 5) {
            pos.x += 20.0f;
        }
        if (i == 6) {
            pos.x -= 20.0f;
        }
        icon = fn_800C5228(ids[i], 0x2A, &pos, (u16)(0x15 - i));
        if (icon != NULL) {
            RowIconOwner *owner = &icon->owner;

            icon->value98 = 6.0f;
            owner->value14 = 2.0f;
            icon->valueB4 = 1.0f;
            icon->valueB0 = 1.0f;
            icon->valueAC = 1.0f;
            icon->value230 = offset.x;
            icon->value234 = offset.y;
            icon->value7C = 0.0f;
            owner->value34 = 10;
            owner->value36 = fn_8019D6A4() * 50.0f + 20.0f;
            owner->value3A = fn_8019D6A4() * 20.0f;
            icon->modeA5 = 4;
            icon->flagsD0 |= 0x4000;
        }
    }
}
