/* fn_8010EDCC to fn_8010FB48: one file. Their constants run back to back from 0x80203C18, and
   fn_8010EDCC's pool holds a double, so it cannot end at 0x80203CA4 on its own. */
#include "game.h"

/* The display pieces fn_800C5228 and fn_800C503C return. */
typedef struct Piece {
    u8 pad0[0x98];
    f32 value98;
    f32 value9C;
    u8 padA0[0xB4 - 0xA0];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    s32 flagsD0;
    s16 valueD4;
    u8 padD6;
    u8 valueD7;
    u8 padD8[0x10B - 0xD8];
    u8 value10B;
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    struct PieceInfo {
        u32 value0;
        u8 kind4; /* copied from the player's 0x90..0x93 bytes */
        u8 state5;
        u8 state6;
        u8 state7;
    } info114;
    u8 pad11C[0x230 - 0x11C];
    f32 value230;
    f32 value234;
    f32 value238;
} Piece;

/* A bit array whose bit 0 is the top bit of the first word. */
typedef struct BitSet {
    u32 words[2];
} BitSet;

/* The player fields this file touches, by offset. */
typedef struct Player {
    u8 pad0[0x84];
    u32 value84;
    u8 pad88[0x90 - 0x88];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 kind94;
    u8 value95;
    u8 pad96[0x17C - 0x96];
    BitSet flags17C;
    u8 pad184[0x2EC - 0x184];
    f32 angle2EC;
    u8 pad2F0[0xFF8 - 0x2F0];
    Piece *piecesFF8[18]; /* Game+0xE6 of them are filled */
    Piece *piece1040;
    u8 pad1044[0x1064 - 0x1044];
    Piece *piece1064; /* tens, then ones, of Game+0xF2 */
    Piece *piece1068;
    Piece *piece106C;
    u8 pad1070[0x1074 - 0x1070];
    Piece *piece1074; /* piece 0x4F, then the two digits of Game+0xFC */
    Piece *piece1078;
    Piece *piece107C;
    Piece *piece1080; /* piece 0x4A, then the two digits of Game+0xFE */
    Piece *piece1084;
    Piece *piece1088;
    Piece *piece108C;
    u8 pad1090[0x10D2 - 0x1090];
    u16 value10D2;
    u8 pad10D4[0x10E4 - 0x10D4];
    u8 value10E4;
    u8 pad10E5[0x10F0 - 0x10E5];
    f32 timer10F0;
    u8 pad10F4[0x110C - 0x10F4];
    s32 value110C;
    u8 pad1110[0x28F8 - 0x1110];
    u8 count28F8; /* fn_8010EDCC counts the groups at 0x1074, 0x1080 and 0x108C it creates */
} Player;

/* Words of Game that game.h does not name. */
typedef struct GameView {
    u8 pad0[0xE4];
    s16 valueE4;
    s16 valueE6;
    u8 padE8[0xF2 - 0xE8];
    s16 valueF2;
    u32 flagsF4;
    u8 padF8[0xFC - 0xF8];
    s16 valueFC;
    s16 valueFE;
    u8 pad100[0x52432 - 0x100];
    u8 value52432;
    u8 pad52433[0x52452 - 0x52433];
    u8 value52452;
} GameView;

typedef struct PartSpec {
    u16 type;
    u16 slot;
    f32 x;
    f32 y;
    f32 z;
} PartSpec;

#define G ((GameView *)lbl_803381B0)

extern PartSpec lbl_80227240[];
extern u8 lbl_80227400[];

s32 fn_800C3358(Piece *piece, s32 id);
Piece *fn_800C503C(s32 type, s32 tag, u32 owner, s32 slot);
Piece *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 layer);
void fn_800F97A4(Player *player);
void fn_800F9C20(Player *player, s32 flag);
void fn_8010EC3C(Piece *piece, s32 flags);
void fn_8010ECAC(Player *player);
void *fn_80129D10(s32, s32);
void fn_8019CAC0(Piece *piece);

/* Creates the player's display pieces: the fixed ones, one per unit of Game+0xE6, and the
   two-digit counts at Game+0xF2, 0xFC and 0xFE (the digits are pieces 0x7F to 0x88). */
void fn_8010EDCC(Player *player)
{
    GameVec3 pos;
    Piece *piece;
    u32 i;
    u32 count;

    fn_8010ECAC(player);
    pos.z = 0.0f;
    pos.x = 38.0f;
    pos.y = 24.0f;
    piece = fn_800C5228(0xD4, 7, &pos, 15);
    if (piece != NULL) {
        piece->value98 = 0.8f;
        fn_8010EC3C(piece, 0);
    }
    for (i = 0; i < G->valueE6; i++) {
        piece = player->piecesFF8[i];
        if (piece != NULL) {
            fn_8019CAC0(piece);
        }
        pos.x = i * 28 + 90;
        pos.y = 24.0f;
        piece = fn_800C5228(0xD6, 7, &pos, (u16)(21 - i));
        if (piece != NULL) {
            if (i < G->valueE4) {
                piece->value10B = 0;
            }
            fn_8010EC3C(piece, 0);
        }
        player->piecesFF8[i] = piece;
    }
    pos.x = 38.0f;
    pos.y = 64.0f;
    piece = fn_800C5228(0xD5, 7, &pos, 15);
    if (piece != NULL) {
        piece->value98 = 0.8f;
        fn_8010EC3C(piece, 0);
    }
    pos.x = 85.0f;
    pos.y = 70.0f;
    piece = fn_800C5228(0xD7, 7, &pos, 13);
    if (piece != NULL) {
        piece->flagsD0 |= 2;
        fn_8010EC3C(piece, 0);
    }
    pos.x = 144.0f;
    pos.y = 64.0f;
    piece = fn_800C5228(0xD8, 7, &pos, 13);
    if (piece != NULL) {
        fn_8010EC3C(piece, 0);
    }
    pos.x = 294.0f;
    pos.y = 64.0f;
    piece = fn_800C5228(0xD9, 7, &pos, 13);
    if (piece != NULL) {
        fn_8010EC3C(piece, 0);
    }
    pos.x = 294.0f;
    pos.y = 64.0f;
    piece = fn_800C5228(0xDA, 7, &pos, 16);
    if (piece != NULL) {
        fn_8010EC3C(piece, 0);
    }
    pos.x = 402.0f;
    pos.y = 70.0f;
    piece = fn_800C5228(0xD7, 7, &pos, 13);
    if (piece != NULL) {
        piece->flagsD0 |= 6;
        fn_8010EC3C(piece, 0);
    }
    pos.x = 452.0f;
    pos.y = 94.0f;
    piece = fn_800C5228(0xDB, 7, &pos, 16);
    if (piece != NULL) {
        piece->valueD7 = 12;
        fn_8010EC3C(piece, 0);
    }
    pos.x = 478.0f;
    pos.y = 72.0f;
    piece = fn_800C5228(0xDC, 7, &pos, 15);
    if (piece != NULL) {
        fn_8010EC3C(piece, 0);
    }
    fn_800F9C20(player, 1);
    pos.x = 440.0f;
    pos.y = 110.0f;
    piece = fn_800C5228(0xF, 7, &pos, 17);
    if (piece != NULL) {
        fn_8010EC3C(piece, 0x80);
    }
    pos.x = 400.0f;
    pos.y = 108.0f;
    piece = fn_800C5228(0xC2, 7, &pos, 12);
    if (piece != NULL) {
        piece->value98 = 0.7f;
        fn_8010EC3C(piece, 0);
    }
    fn_800F97A4(player);
    pos.x = 48.0f;
    pos.y = 426.0f;
    piece = fn_800C5228(4, 8, &pos, 17);
    if (piece != NULL) {
        fn_8010EC3C(piece, 0x81);
    }
    pos.x = 30.0f;
    pos.y = 442.0f;
    piece = fn_800C5228(0x24, 8, &pos, 16);
    if (piece != NULL) {
        piece->value98 = 0.75f;
        fn_8010EC3C(piece, 1);
    }
    if (G->valueF2 > 99) {
        count = 99;
    } else {
        count = G->valueF2;
    }
    pos.x = 50.0f;
    pos.y = 426.0f;
    piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 15);
    if (piece != NULL) {
        fn_8010EC3C(piece, 1);
        piece->value98 = 0.5f;
    }
    player->piece1064 = piece;
    pos.x = 66.0f;
    pos.y = 426.0f;
    piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 15);
    if (piece != NULL) {
        fn_8010EC3C(piece, 1);
        piece->value98 = 0.5f;
    }
    player->piece1068 = piece;
    player->count28F8 = 0;
    pos.z = 0.0f;
    if ((G->flagsF4 & 8) && G->valueFC != 0) {
        pos.x = 100.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(0x4F, 8, &pos, 15);
        if (piece != NULL) {
            piece->value98 = 0.7f;
            fn_8010EC3C(piece, 1);
        }
        player->piece1074 = piece;
        if (G->valueFC > 99) {
            count = 99;
        } else {
            count = G->valueFC;
        }
        pos.x = 92.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
        if (piece != NULL) {
            fn_8010EC3C(piece, 1);
            piece->value98 = 0.5f;
        }
        player->piece1078 = piece;
        pos.x = 108.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
        if (piece != NULL) {
            fn_8010EC3C(piece, 1);
            piece->value98 = 0.5f;
        }
        player->piece107C = piece;
        player->count28F8++;
    }
    if ((G->flagsF4 & 0x2000) && G->valueFE != 0) {
        pos.x = 132.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(0x4A, 8, &pos, 15);
        if (piece != NULL) {
            piece->value98 = 0.7f;
            fn_8010EC3C(piece, 1);
        }
        player->piece1080 = piece;
        if (G->valueFE > 99) {
            count = 99;
        } else {
            count = G->valueFE;
        }
        pos.x = 124.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
        if (piece != NULL) {
            fn_8010EC3C(piece, 1);
            piece->value98 = 0.5f;
        }
        player->piece1084 = piece;
        pos.x = 140.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
        if (piece != NULL) {
            fn_8010EC3C(piece, 1);
            piece->value98 = 0.5f;
        }
        player->piece1088 = piece;
        player->count28F8++;
    }
    if (G->flagsF4 & 0x4000) {
        pos.x = 164.0f;
        pos.y = 426.0f;
        piece = fn_800C5228(0x4B, 8, &pos, 15);
        if (piece != NULL) {
            piece->value98 = 0.7f;
            fn_8010EC3C(piece, 1);
        }
        player->piece108C = piece;
        player->count28F8++;
    }
}

void fn_8010F5F8(Player *player)
{
    if (player->kind94 != 4) {
        player->flags17C.words[0] &= 0x7FF;
    }
}

void fn_8010F614(Player *player, s32 unused, u32 first, u32 second)
{
    if (player->kind94 == 4) {
        player->flags17C.words[0] |= 0x10000000;
        return;
    }
    fn_8010F5F8(player);
    if (player->value10E4 != 0) {
        player->flags17C.words[0] |= 0x90000000;
        if (lbl_803381B0->flagsA8C & 0x800) {
            player->flags17C.words[0] |= 0x20000000;
        } else {
            player->flags17C.words[0] |= 0x40000000;
        }
        player->flags17C.words[0] |= 0x0E000000;
        second += 7;
        first += 10;
        if (player->kind94 == 6) {
            second = 7;
            first = 10;
        }
        player->value95 = 0;
        G->value52432 = 1;
    } else {
        player->value95 = 1;
        second += 15;
        first += 18;
        player->flags17C.words[0] |= 0x60000;
        G->value52432 = 0;
    }
    player->flags17C.words[second >> 5] |= 0x80000000 >> (second & 0x1F);
    player->flags17C.words[first >> 5] |= 0x80000000 >> (first & 0x1F);
}

static inline void setBit(BitSet *set, u32 bit)
{
    set->words[bit >> 5] |= 0x80000000 >> (bit & 0x1F);
}

void fn_8010F73C(Player *player, s32 arm, s32 leg)
{
    if (player->kind94 == 4) {
        return;
    }
    if (arm == 10 || arm == 18) {
        arm = 0;
    } else if (arm == 11 || arm == 19) {
        arm = 1;
    } else if (arm == 12 || arm == 20) {
        arm = 2;
    }
    if (leg == 7 || leg == 15) {
        leg = 0;
    } else if (leg == 8 || leg == 16) {
        leg = 1;
    } else if (leg == 9 || leg == 17) {
        leg = 2;
    }
    player->flags17C.words[0] &= ~0x01F80000;
    player->flags17C.words[0] &= ~0x0001F800;
    if (player->value10E4 != 0) {
        leg += 7;
        setBit(&player->flags17C, leg);
        arm += 10;
        setBit(&player->flags17C, arm);
    } else {
        leg += 15;
        setBit(&player->flags17C, leg);
        arm += 18;
        setBit(&player->flags17C, arm);
    }
    if (player->kind94 == 6 && player->value10E4 != 0) {
        player->flags17C.words[0] |= 0x01200000;
    }
}

void fn_8010F878(Player *player, u32 n, Piece *piece)
{
    struct PieceInfo *info;

    if (piece == NULL) {
        return;
    }
    piece->value10C = 0x01040100;
    piece->valueB4 = 180.0f;
    piece->flagsD0 |= 0x80000000;
    info = &piece->info114;
    if (n > 17) {
        piece->value98 = 2.0f;
    } else if (n % 9 == 8) {
        piece->value98 = 1.8f;
    }
    piece->value9C = 0.02f;
    if (player->angle2EC == 3.1415927f) {
        piece->value230 = -lbl_80227240[n].x;
        piece->flagsD0 |= 4;
    } else {
        piece->value230 = lbl_80227240[n].x;
    }
    piece->value234 = lbl_80227240[n].y;
    piece->value238 = lbl_80227240[n].z;
    piece->valueD4 = n % 9 == 0 ? 50 : -1;
    if (n - 9 <= 8) {
        piece->valueD4 = -1;
        piece->value98 = 1.6f;
    }
    info->value0 = 0;
    info->kind4 = player->kind90;
    info->state5 = player->state91;
    info->state6 = player->state92;
    info->state7 = player->state93;
}

void fn_8010F9EC(Player *player, s32 type)
{
    Piece *piece;
    s32 index;
    PartSpec *spec;

    if ((lbl_803381B0->flagsAA4 & 0x40000000) || (player->value10E4 != 0 && (player->value10D2 & 3) == 3)) {
        index = type + 9;
        piece = player->piece106C;
        if (piece != NULL && piece->flagsD0 < 0 && fn_800C3358(piece, 0x163)) {
            fn_8019CAC0(piece);
        }
        spec = &lbl_80227240[index];
        piece = fn_800C503C(spec->type, 0x2D, player->value84, spec->slot);
        fn_8010F878(player, index, piece);
        player->piece106C = piece;
    }
    if (player->value110C != 0) {
        fn_80129D10(0, 0x43);
        index = type;
        if (G->value52452 > 1) {
            index += 18;
        }
        piece = player->piece1040;
        if (piece != NULL && piece->flagsD0 < 0) {
            fn_8019CAC0(piece);
        }
        spec = &lbl_80227240[index];
        piece = fn_800C503C(spec->type, 1, player->value84, spec->slot);
        fn_8010F878(player, index, piece);
        player->piece1040 = piece;
    }
}

void fn_8010FB48(Player *player, s32 index)
{
    f32 dt = lbl_803381B0->value52484;
    Piece *piece;
    struct PieceInfo *info;

    if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
        piece = player->piece106C;
        if (piece != NULL && fn_800C3358(piece, 0x163)) {
            fn_8019CAC0(piece);
        }
        player->piece106C = NULL;
    }
    if (!(lbl_803381B0->flagsAA4 & 0x40000000) && (player->value10E4 == 0 || (index & 3) != 3)) {
        return;
    }
    player->timer10F0 += dt;
    if (player->timer10F0 >= 48.0f) {
        player->timer10F0 = 0.0f;
    }
    piece = fn_800C503C(0x13F, 0x2D, player->value84, lbl_80227400[index]);
    if (piece != NULL) {
        info = &piece->info114;
        piece->value10C = 0x01040100;
        piece->valueB4 = 180.0f;
        piece->value98 = 1.25f;
        piece->value238 = 20.0f;
        info->value0 = 2;
        info->kind4 = player->kind90;
        info->state5 = player->state91;
        info->state6 = player->state92;
        info->state7 = player->state93;
    }
}
