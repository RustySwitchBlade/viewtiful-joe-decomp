/* fn_800FD90C to fn_800FE1AC: one file. Their constants are one pool, 0x80202FC0..0x80202FE8: fn_800FD90C's
   double needs an 8-aligned object, and fn_800FE1AC's first constant follows at 0x80202FCC without padding. */
#include "game.h"

/* The player fields this file touches, by offset. */
typedef struct {
    u8 pad0[0x84];
    u32 value84;
    u8 pad88[0x90 - 0x88];
    u8 kind90;
    u8 state91;
    u8 pad92[0x94 - 0x92];
    u8 value94;
    u8 value95;
    u8 pad96[0x794 - 0x96];
    u8 group794;
    u8 pad795[0x10E4 - 0x795];
    u8 value10E4;
    u8 pad10E5[0x10E9 - 0x10E5];
    u8 value10E9;
    u8 pad10EA[0x111E - 0x10EA];
    s16 timer111E;
    s16 pulse1120; /* above 0 the level's colour brightens, below it darkens */
    s16 pulse1122; /* the same for the length's colour */
    u8 pad1124[0x112A - 0x1124];
    s16 vfxReserve; /* named in fn_800FC6E8.c, as a guess */
    u8 pad112C[0x2900 - 0x112C];
    s8 offset2900;
    s8 offset2901;
    u8 pad2902[0x2938 - 0x2902];
    s16 value2938;
    s16 value293A;
    s16 value293C;
    s16 value293E;
} Player;

typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[0x6C - 0x14];
    s32 value6C;
} GaugePrim;

/* An object made by fn_800C503C. */
typedef struct {
    u8 pad0[0x88];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    u8 padA0[0xD0 - 0xA0];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10B - 0xD6];
    u8 value10B;
    u8 pad10C[0x114 - 0x10C];
    u32 flags114;
    u8 pad118[0x238 - 0x118];
    f32 value238;
} Effect;

/* Fields of Game this file touches, by offset; game.h names only flagsA70 and flagsA98. The gauge's names are
   from fn_800FC6E8.c. */
typedef struct {
    u8 pad0[0xE0];
    s16 vfxGauge;
    s16 vfxGaugeLength;
    u8 padE4[0xF4 - 0xE4];
    s32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 mode160;
    u8 pad161[0xA70 - 0x161];
    u32 flagsA70;
    u8 padA74[0xA98 - 0xA74];
    u32 flagsA98;
    u8 padA9C[0x4E10C - 0xA9C];
    GaugePrim *prim4E10C;
    GaugePrim *prim4E110;
    GaugePrim *prim4E114;
    GaugePrim *prim4E118;
    GaugePrim *prim4E11C;
    u8 pad4E120[0x5245E - 0x4E120];
    s16 levelRed, levelGreen, levelBlue;    /* 0x5245E */
    s16 lengthRed, lengthGreen, lengthBlue; /* 0x52464 */
} GameVfx;

#define GAME ((GameVfx *)lbl_803381B0)

extern u32 lbl_8026E958[];

Effect *fn_800C503C(s32, s32, u32, s32);
void fn_800EA618(void *, Player *, s32);
GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8);
s32 fn_8010F614(Player *, s32, s32, s32);
GaugePrim *fn_80009BF4(GaugePrim *prim, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, u32 color0, u32 color1,
                       u32 color2, u32 color3, s32 value60, u32 value5C);
s32 fn_80129D10(s32, s32);
s32 fn_8019D630(void);

void fn_800FE184(void);

/* Calls fn_80009BF4 with the four corners of a rectangle, moved by the player's offset2900 and offset2901, and their
   four colors. Mode 0 clears the two colors on the left, mode 1 masks the two on the right with 0x3F3F3FFF and
   mode 2 uses the same color for all; any other mode leaves them unset, but the linked callers pass 0 or 2. */
void fn_800FD90C(GaugePrim *prim, s32 arg1, s32 x, s32 y, s32 width, s32 height, u32 color, u32 mode) {
    Player *player = (Player *)&lbl_802C6280;
    GameVec3 points[4];
    u32 colors[4];

    points[0].x = x + player->offset2900;
    points[0].y = y + player->offset2901;
    points[0].z = 0.0f;
    points[1].x = x + player->offset2900 + width;
    points[1].y = y + player->offset2901;
    points[1].z = 0.0f;
    points[2].x = x + player->offset2900;
    points[2].y = y + player->offset2901 + height;
    points[2].z = 0.0f;
    points[3].x = x + width + player->offset2900;
    points[3].y = y + height + player->offset2901;
    points[3].z = 0.0f;
    switch (mode) {
    case 0:
        colors[0] = 0;
        colors[1] = color;
        colors[2] = 0;
        colors[3] = color;
        break;
    case 1:
        colors[0] = color;
        colors[1] = color & 0x3F3F3FFF;
        colors[2] = color;
        colors[3] = color & 0x3F3F3FFF;
        break;
    case 2:
        colors[0] = colors[1] = colors[2] = colors[3] = color;
        break;
    }
    fn_80009BF4(prim, &points[0], &points[1], &points[2], &points[3], colors[0], colors[1], colors[2], colors[3],
                arg1 + 6, 0x10001);
}

/* Sets position, size and colour of five primitives from the VFX gauge's level, length and
   reserve, one unit of width per five of gauge, and steps the two colours that pulse. When bit
   0x08000000 of flagsA70 is set it only clears 0x4 in each primitive's flags. */
void fn_800FDAE8(Player *player) {
    u32 color; /* for prim4E110 only its alpha */
    s16 width;
    s32 start; /* for prim4E11C the width */

    if (GAME->flagsA70 & 0x08000000) {
        GAME->prim4E10C->flags10 &= ~4;
        GAME->prim4E110->flags10 &= ~4;
        GAME->prim4E118->flags10 &= ~4;
        GAME->prim4E114->flags10 &= ~4;
        GAME->prim4E11C->flags10 &= ~4;
        return;
    }
    if (player->value95 == 3) {
        return;
    }

    player->value2938 += 10;
    if (GAME->vfxGauge + 450 <= player->value2938) {
        player->value2938 = 0;
        player->value293A = 0;
    }

    if (player->value10E4 != 0 && GAME->vfxGauge <= 200) {
        if (--player->pulse1122 > 0) {
            GAME->lengthRed += 0x10;
            if (GAME->lengthRed > 0x8C) {
                GAME->lengthRed = 0x8C;
            }
            GAME->lengthGreen += 0x10;
            if (GAME->lengthGreen > 0x8C) {
                GAME->lengthGreen = 0x8C;
            }
            GAME->lengthBlue += 0x10;
            if (GAME->lengthBlue > 0x14) {
                GAME->lengthBlue = 0x14;
            }
        } else {
            GAME->lengthRed -= 0x10;
            if (GAME->lengthRed < 0x20) {
                GAME->lengthRed = 0x20;
            }
            GAME->lengthGreen -= 0x10;
            if (GAME->lengthGreen < 0x20) {
                GAME->lengthGreen = 0x20;
            }
            GAME->lengthBlue -= 0x10;
            if (GAME->lengthBlue < 0x20) {
                GAME->lengthBlue = 0x20;
            }
            if (player->pulse1122 < -20) {
                player->pulse1122 = 20;
            }
        }
        color = (GAME->lengthRed << 24) | (GAME->lengthGreen << 16) | (GAME->lengthBlue << 8) | 0xFF;
    } else {
        player->pulse1122 = 20;
        color = 0x202020FF;
    }
    fn_800FD90C(GAME->prim4E10C, 9, 0x5E, 0x30, (s16)(GAME->vfxGaugeLength / 5), 0x20, color, 2);

    if (player->timer111E > 0) {
        if (player->timer111E < 60) {
            color = player->timer111E * 3;
        } else {
            color = 0xFF;
        }
        width = player->value293C / 5;
        start = (s16)(player->value293E / 5);
        fn_800FD90C(GAME->prim4E110, 8, start + 0x5E, 0x30, width - start, 0x20, color + 0xA0101000, 2);
        if (--player->timer111E <= 0) {
            player->timer111E = 0;
        }
    } else {
        GAME->prim4E110->flags10 &= ~4;
    }

    if (GAME->flagsF4 >= 0) {
        color = 0x07F8FAA0;
        fn_800FE184();
        player->pulse1120 = 60;
    } else {
        if (--player->pulse1120 > 0) {
            GAME->levelRed += 0x10;
            if (GAME->levelRed > 0xFF) {
                GAME->levelRed = 0xFF;
            }
            GAME->levelGreen += 0x10;
            if (GAME->levelGreen > 0xFF) {
                GAME->levelGreen = 0xFF;
            }
            GAME->levelBlue += 0x10;
            if (GAME->levelBlue > 0xFF) {
                GAME->levelBlue = 0xFF;
            }
        } else {
            GAME->levelRed -= 0x10;
            if (GAME->levelRed < 0xFA) {
                GAME->levelRed = 0xFA;
            }
            GAME->levelGreen -= 0x10;
            if (GAME->levelGreen < 0x8A) {
                GAME->levelGreen = 0x8A;
            }
            GAME->levelBlue -= 0x10;
            if (GAME->levelBlue < 0xFB) {
                GAME->levelBlue = 0xFB;
            }
            if (player->pulse1120 < -60) {
                player->pulse1120 = 60;
            }
        }
        color = (GAME->levelRed << 24) | (GAME->levelGreen << 16) | (GAME->levelBlue << 8) | 0xFF;
    }

    if (GAME->vfxGauge < 0) {
        width = 0;
    } else if (GAME->vfxGauge > GAME->vfxGaugeLength) {
        width = GAME->vfxGaugeLength / 5;
    } else {
        width = GAME->vfxGauge / 5;
    }
    fn_800FD90C(GAME->prim4E118, 8, 0x5E, 0x30, width, 0x20, color, 2);

    start = (s16)(player->vfxReserve / 5);
    if (player->vfxReserve > 0) {
        fn_800FD90C(GAME->prim4E11C, 8, width + 0x5E, 0x30, start, 0x20, 0x62F73FE0, 2);
    } else {
        GAME->prim4E11C->flags10 &= ~4;
    }

    if (GAME->flagsF4 >= 0) {
        color = 0x07F8FAE0;
    } else {
        color = (GAME->levelRed << 24) | (GAME->levelGreen << 16) | (GAME->levelBlue << 8) | 0xE0;
    }
    if (player->value2938 > GAME->vfxGauge) {
        width = GAME->vfxGauge / 5;
    } else {
        width = player->value2938 / 5;
    }
    start = (player->value2938 - 450) / 5;
    if (start < 0) {
        start = 0;
    }
    fn_800FD90C(GAME->prim4E114, 8, start + 0x5E, 0x30, width - start, 0x20, color, 0);
    GAME->prim4E114->value6C = 1;
}

/* Sets the level's colour to 7, 0xF8, 0xFA. */
void fn_800FE184(void) {
    GAME->levelRed = 7;
    GAME->levelGreen = 0xF8;
    GAME->levelBlue = 0xFA;
}

void fn_800FE1A8(void) {
}

/* Sets the player's value10E4 when the VFX gauge is above 499 and clears it when the gauge is 0 or
   less, with the sounds and objects of each change. When mode160 is 8, value95 is not 2, bit
   0x08000000 of flagsA70 is clear and arg1 is not 0, setting it also needs bit 0x10 of lbl_8026E958,
   and that bit clears it whatever the gauge holds. Returns 1
   if value10E4 changed. */
s32 fn_800FE1AC(Player *player, s32 arg1) {
    Effect *effect;
    GameEntity *child;

    if (player->kind90 == 1 && player->state91 == 0x1E) {
        return 0;
    }
    if (GAME->mode160 == 8 && player->value95 != 2 && !(GAME->flagsA70 & 0x08000000) && arg1 != 0) {
        if (GAME->vfxGauge > 499 && player->value10E4 == 0) {
            if (lbl_8026E958[0] & 0x10) {
                goto set;
            }
            return 0;
        }
        if (player->value10E4 != 0 && (lbl_8026E958[0] & 0x10)) {
            goto clear;
        }
    }

    if (GAME->vfxGauge > 499 && player->value10E4 == 0) {
    set:
        player->value10E4 = 1;
        if (player->value95 != 2 && player->value94 != 4) {
            fn_8010F614(player, 0, 0, 0);
            if (arg1 != 0) {
                if (fn_8019D630() & 1) {
                    fn_80129D10(0, 0x29);
                } else {
                    fn_80129D10(0, 0x2A);
                }
                effect = fn_800C503C(0x12F, 1, player->value84, 2);
                if (effect != NULL) {
                    effect->flagsD0 |= 0x2000;
                    effect->value98 = 0.2f;
                    effect->value10B = 2;
                    effect->value238 = 40.0f;
                    effect->value88 = 87.890625f;
                    effect->value9C = 0.06f;
                    effect->valueD4 = -1;
                    effect->flags114 |= 2;
                }
                effect = fn_800C503C(0x12F, 1, player->value84, 2);
                if (effect != NULL) {
                    effect->flagsD0 |= 0x2000;
                    effect->value98 = 0.2f;
                    effect->value10B = 2;
                    effect->value238 = 40.0f;
                    effect->value88 = -87.890625f;
                    effect->value9C = 0.06f;
                    effect->valueD4 = -1;
                    effect->flags114 |= 2;
                }
                fn_80129D10(0, 0x58);
            }
        } else if (arg1 != 0) {
            fn_80129D10(0, 0x58);
            fn_80129D10(1, 0x1C);
        }
        GAME->flagsA98 &= ~0x18000;
        player->value10E9 = 1;
        return 1;
    }

    if (GAME->vfxGauge <= 0 && player->value10E4 != 0) {
    clear:
        if ((player->kind90 == 1 && player->state91 == 0x15) ||
            (player->kind90 == 1 && player->state91 == 0x1B)) {
            return 0;
        }
        player->value10E4 = 0;
        if (player->value94 == 6 && player->value95 == 0) {
            child = fn_800F47C8(-1, 7, 0xEA, 3, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, player->group794);
            if (child != NULL) {
                fn_800EA618(&child->unk250, player, 4);
                child->flags178 |= 0x80000;
            }
            child = fn_800F47C8(-1, 7, 0xEB, 3, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, player->group794);
            if (child != NULL) {
                fn_800EA618(&child->unk250, player, 4);
                child->flags178 |= 0x80000;
                child->flags8C |= 0x10;
                child->alpha277 = 0x80;
            }
        }
        if (player->value95 != 2 && player->value94 != 4) {
            fn_8010F614(player, 0, 0, 0);
            if (arg1 != 0) {
                if (fn_8019D630() & 1) {
                    fn_80129D10(0, 0x2B);
                } else {
                    fn_80129D10(0, 0x2C);
                }
                effect = fn_800C503C(0x120, 1, player->value84, 2);
                if (effect != NULL) {
                    effect->flagsD0 |= 0x2000;
                    effect->value238 = 40.0f;
                    effect->value9C = 0.3f;
                    effect->valueD4 = -1;
                }
                fn_80129D10(0, 0x59);
            }
        } else if (arg1 != 0) {
            fn_80129D10(0, 0x59);
            fn_80129D10(1, 0x1B);
        }
        if (GAME->mode160 != 8) {
            GAME->flagsA98 |= 0x8000;
        }
        player->value10E9 = 0;
        return 1;
    }
    return 0;
}
