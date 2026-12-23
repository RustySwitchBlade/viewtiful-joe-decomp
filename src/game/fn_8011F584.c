/* fn_8011F584 and fn_8011F7FC: one file. The first one's constants hold a double, so they cannot end
   at 0x80205194 on their own. */
#include "game.h"
#include "game_math.h"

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
    u8 pad0[0x1064];
    Piece *piece1064; /* tens, then ones, of Game+0xF2 */
    Piece *piece1068;
    u8 pad106C[0x28E8 - 0x106C];
    s32 value28E8;
    u8 pad28EC[0x2904 - 0x28EC];
    s32 shown2904; /* the Game+0xF8 value pieces291C was last updated for */
    u8 pad2908[0x291C - 0x2908];
    Piece *pieces291C[6]; /* the digits of Game+0xF8, ones first */
} Player;

typedef struct GameView {
    u8 pad0[0xF2];
    s16 valueF2;
    u8 padF4[0xF8 - 0xF4];
    s32 valueF8;
} GameView;

#define G ((GameView *)lbl_803381B0)

s32 fn_800C3358(Piece *piece, u16 id);
Piece *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 layer);
void fn_8019CAC0(Piece *piece);

/* Takes up to 1000 per call off both value28E8 and Game+0xF8. When Game+0xF8 differs from the value last
   shown, removes the old digit pieces and creates new ones (the digits are pieces 0x7F to 0x88), without
   leading zeros and capped at 999999. The branch that reuses a piece never runs: all six were just cleared. */
void fn_8011F584(Player *player)
{
    GameVec3 pos;
    Piece *piece;
    Piece *created;
    u32 digits;
    u32 value;
    u32 i;
    u32 id;
    s32 left;

    if (player->value28E8 > 0) {
        left = player->value28E8 - 1000;
        if (left < 0) {
            player->value28E8 = 0;
            G->valueF8 -= 1000;
            G->valueF8 -= left;
        } else {
            player->value28E8 = left;
            G->valueF8 -= 1000;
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
        for (i = 0; i < 6; i++) {
            piece = player->pieces291C[i];
            if (piece != NULL) {
                fn_8019CAC0(piece);
            }
            player->pieces291C[i] = NULL;
        }
        pos.y = 74.0f;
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
            pos.x = 480 - i * 14;
            created = fn_800C5228(id, 0x32, &pos, 10);
            if (created != NULL) {
                created->value98 = 0.5f;
            }
            player->pieces291C[i] = created;
        }
        player->shown2904 = G->valueF8;
    }
}

/* Creates the two digit pieces of Game+0xF2, capped at 99. */
void fn_8011F7FC(Player *player)
{
    GameVec3 pos;
    u32 count;
    u32 tens;
    Piece *piece;

    pos.z = 0.0f;
    if (G->valueF2 > 98) {
        count = 99;
    } else {
        count = G->valueF2;
    }
    piece = player->piece1064;
    if (piece != NULL) {
        fn_8019CAC0(piece);
    }
    tens = count / 10;
    pos.x = 471.0f;
    pos.y = 300.0f;
    piece = fn_800C5228(tens + 0x7F, 0x32, &pos, 0xB);
    if (piece != NULL) {
        piece->value98 = 0.5f;
        piece->flagsD0 |= 0x2000;
    }
    player->piece1064 = piece;
    piece = player->piece1068;
    if (piece != NULL) {
        fn_8019CAC0(piece);
    }
    pos.x = 487.0f;
    pos.y = 300.0f;
    piece = fn_800C5228(count - tens * 10 + 0x7F, 0x32, &pos, 0xB);
    if (piece != NULL) {
        piece->value98 = 0.5f;
        piece->flagsD0 |= 0x2000;
    }
    player->piece1068 = piece;
}
