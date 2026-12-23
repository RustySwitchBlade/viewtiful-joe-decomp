/* fn_800F97A4 and fn_800F99F0: one file. The first one's constants hold a double, so they cannot end at 0x80202DBC on
   their own. */
#include "game.h"

/* The display pieces fn_800C5228 returns. */
typedef struct Piece {
    u8 pad0[0x98];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA4 - 0xA0];
    u8 valueA4;
    u8 padA5[0xC4 - 0xA5];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 value10C;
    u8 pad110[0x226 - 0x110];
    u16 value226;
} Piece;

/* The player fields this file touches, by offset. */
typedef struct Player {
    u8 pad0[0x28E8];
    s32 value28E8;
    u8 pad28EC[0x2904 - 0x28EC];
    s32 shown2904; /* the Game+0xF8 value pieces291C was last updated for */
    Piece *pieces2908[5]; /* the digits of Game+0x9D0 modulo 50, ones first */
    Piece *pieces291C[6]; /* the digits of Game+0xF8, ones first */
} Player;

typedef struct GameView {
    u8 pad0[0xF8];
    s32 valueF8;
    u8 padFC[0x9D0 - 0xFC];
    s32 value9D0;
} GameView;

#define G ((GameView *)lbl_803381B0)

s32 fn_800C3358(Piece *piece, u16 id);
Piece *fn_800C5228(s32 id, s32 tag, GameVec3 *position, u16 layer);
void fn_8010EC3C(Piece *piece, s32 flags);

/* Moves up to 10 per call from value28E8 to Game+0xF8. When Game+0xF8 differs from the value last shown, updates its
   digit pieces (0x7F to 0x88), without leading zeros and capped at 999999. */
void fn_800F97A4(Player *player)
{
    GameVec3 pos;
    Piece *piece;
    u32 digits;
    u32 value;
    u32 i;
    u32 id;
    s32 left;

    if (player->value28E8 > 0) {
        left = player->value28E8 - 10;
        if (left < 0) {
            player->value28E8 = 0;
            G->valueF8 += 10;
            G->valueF8 += left;
        } else {
            player->value28E8 = left;
            G->valueF8 += 10;
        }
    }
    if (G->valueF8 != player->shown2904) {
        value = G->valueF8;
        digits = 1;
        if (value > 999999) {
            value = 999999;
        }
        for (i = 0; i < 6; i++) {
            if (value % 10 != 0) {
                digits = i + 1;
            }
            value /= 10;
        }
        value = G->valueF8;
        if (value > 999999) {
            value = 999999;
        }
        pos.y = 112.0f;
        pos.z = 0.0f;
        for (i = 0; i < digits; i++, value /= 10) {
            id = value % 10;
            id += 0x7F;
            piece = player->pieces291C[i];
            if (piece != NULL) {
                if (fn_800C3358(piece, id) != 0) {
                    continue;
                }
                piece->flagsD0 &= ~0x2000;
                piece->valueD4 = 0;
                piece->value10C = 0x1040100;
                piece->valueC4 = 0.85f;
                piece->value9C = 0.03f;
                piece->valueA4 = 2;
                piece->value226--;
            }
            pos.x = 489 - i * 14;
            piece = fn_800C5228(id, 7, &pos, 0xF);
            if (piece != NULL) {
                fn_8010EC3C(piece, 0);
                piece->value98 = 0.5f;
            }
            player->pieces291C[i] = piece;
        }
        player->shown2904 = G->valueF8;
    }
}

/* Updates the digit pieces of Game+0x9D0 modulo 50. The number of digits comes from the whole value; a zero digit gets
   no piece, except the ones. */
void fn_800F99F0(Player *player)
{
    GameVec3 pos;
    Piece *piece;
    u32 digits;
    u32 value;
    u32 i;
    u32 digit;

    value = G->value9D0;
    digits = 1;
    if (value > 99999) {
        value = 99999;
    }
    for (i = 0; i < 5; i++) {
        if (value % 10 != 0) {
            digits = i + 1;
        }
        value /= 10;
    }
    value = G->value9D0 % 50;
    if (value > 99999) {
        value = 99999;
    }
    pos.z = 0.0f;
    pos.y = 62.0f;
    for (i = 0; i < digits; i++, value /= 10) {
        digit = value % 10;
        piece = player->pieces2908[i];
        if (piece != NULL) {
            if (fn_800C3358(piece, digit + 0x7F) != 0) {
                continue;
            }
            piece->flagsD0 &= ~0x2000;
            piece->valueD4 = 0;
            piece->value10C = 0x1040100;
            piece->valueC4 = 0.85f;
            piece->value9C = 0.03f;
            piece->valueA4 = 2;
            piece->value226--;
        }
        player->pieces2908[i] = NULL;
        pos.x = 466 - i * 12;
        if (digit != 0 || i == 0) {
            piece = fn_800C5228(digit + 0x7F, 7, &pos, 14 - i);
            if (piece != NULL) {
                fn_8010EC3C(piece, 0);
                piece->value98 = 0.5f;
            }
            player->pieces2908[i] = piece;
        } else {
            player->pieces2908[i] = NULL;
        }
    }
}

/* fn_800F9DD4's constant; it fills this file's section up to 0x80202DE0. */
const f32 lbl_80202DDC __attribute__((section(".rodata"))) = 10.0f;
