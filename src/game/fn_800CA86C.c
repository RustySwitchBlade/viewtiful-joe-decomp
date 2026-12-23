/* What an effect does once fn_800CA6F0 finds it within 80 units of its target, by kind: 0 to 2
   raise Game+0xE4 (fn_800F93F8), 3 to 5 fill the gauge at Game+0xE0, and 7, 0x55 and 0x56 raise
   the counts at Game+0xF2, 0xFC and 0xFE and redraw their digits. */
#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 pad0[0x95];
    u8 value95;
    u8 pad96[0x1064 - 0x96];
    struct Piece *piece1064;
    struct Piece *piece1068;
    u8 pad106C[0x1074 - 0x106C];
    struct Piece *piece1074;
    struct Piece *piece1078;
    struct Piece *piece107C;
    struct Piece *piece1080;
    struct Piece *piece1084;
    struct Piece *piece1088;
    u8 pad108C[0x1124 - 0x108C];
    f32 value1124;
    s16 value1128;
    s16 reserve;
    u8 pad112C[0x28E8 - 0x112C];
    s32 value28E8;
} Player;

typedef struct {
    u8 pad0[0xE0];
    s16 gauge;
    s16 gaugeLength;
    s16 valueE4;
    s16 valueE6;
    u8 padE8[0xF2 - 0xE8];
    s16 valueF2;
    u32 flagsF4;
    u8 padF8[0xFC - 0xF8];
    s16 valueFC;
    s16 valueFE;
} GameView;

typedef struct Piece {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xA4 - 0x9C];
    u8 stateA4;
    u8 padA5[0xC9 - 0xA5];
    u8 valueC9;
    u8 padCA[0x222 - 0xCA];
    u16 value222;
    u8 pad224[2];
    u16 value226;
} Piece;

typedef struct {
    u8 pad0[0x114];
    u32 kind;
} Effect;

#define G ((GameView *)lbl_803381B0)
#define P ((Player *)&lbl_802C6280)

s32 fn_80129D10(s32, s32);
void fn_800D73B8(s32);
void fn_800D75D4(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800A0430(void);
Piece *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_8010EC3C(Piece *, s32);
void fn_800F93F8(s32);

void fn_800CA86C(Effect *effect)
{
    GameVec3 pos;
    Player *player = P;
    s32 amount = 0;
    Piece *piece;
    s32 count;

    pos.z = 0.0f;
    switch (effect->kind) {
    case 0:
        fn_80129D10(0, 0x5D);
        if (player->value95 != 2) {
            fn_80129D10(0, 8);
        } else {
            fn_80129D10(1, 0x1A);
        }
        amount = 1;
        fn_800D73B8(3);
        if (G->valueE6 <= G->valueE4) {
            player->value28E8 += 10;
        }
        break;
    case 1:
        fn_80129D10(0, 0x5D);
        if (player->value95 != 2) {
            fn_80129D10(0, 9);
        } else {
            fn_80129D10(1, 0x1A);
        }
        amount = 3;
        fn_800D73B8(4);
        fn_800D75D4(6);
        if (G->valueE6 <= G->valueE4) {
            player->value28E8 += 30;
        }
        break;
    case 2:
        fn_80129D10(0, 0x5D);
        if (player->value95 != 2) {
            fn_80129D10(0, 10);
        } else {
            fn_80129D10(1, 0x1A);
        }
        amount = 5;
        fn_800D73B8(5);
        fn_800D75D4(7);
        if (G->valueE6 <= G->valueE4) {
            player->value28E8 += 50;
        }
        break;
    case 3:
        fn_80129D10(0, 0x39);
        if (G->gauge + player->reserve >= 1500) {
            player->value28E8 += 10;
        } else {
            G->gauge += 50;
            if (G->gauge > G->gaugeLength) {
                player->reserve += G->gauge - G->gaugeLength;
                G->gauge = G->gaugeLength;
            }
            if (G->gauge + player->reserve >= 1500) {
                player->reserve = 1500 - G->gauge;
            }
            if (player->reserve < 0) {
                player->reserve = 0;
            }
        }
        break;
    case 4:
        fn_80129D10(0, 0x20);
        fn_80129D10(0, 0x5D);
        if (G->gauge + player->reserve >= 1500) {
            player->value28E8 += 20;
        } else {
            G->gauge += 400;
            if (G->gauge > G->gaugeLength) {
                player->reserve += G->gauge - G->gaugeLength;
                G->gauge = G->gaugeLength;
            }
            if (G->gauge + player->reserve >= 1500) {
                player->reserve = 1500 - G->gauge;
            }
            if (player->reserve < 0) {
                player->reserve = 0;
            }
        }
        break;
    case 5:
        fn_80129D10(0, 0x7F);
        fn_80129D10(0, 0x5D);
        G->gauge = G->gaugeLength;
        if (G->gauge + player->reserve >= 1500) {
            player->reserve = 1500 - G->gauge;
        }
        if (player->reserve < 0) {
            player->reserve = 0;
        }
        G->flagsF4 |= 0x80000000;
        player->value1124 = 1800.0f;
        player->value1128 = 18000;
        break;
    case 6:
        fn_80129D10(0, 0x65);
        fn_800E28FC(0x14000000, -1, 0, 10, 0);
        fn_800A0430();
        break;
    case 7:
        fn_80129D10(0, 0x22);
        fn_80129D10(0, 0x63);
        G->valueF2++;
        if (G->valueF2 > 99) { count = 99; } else { count = G->valueF2; }
        piece = player->piece1064;
        if (piece->value222 != count / 10 + 0x7F) {
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->stateA4 = 1;
            }
            pos.x = 50.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 15);
            if (piece != NULL) {
                fn_8010EC3C(piece, 1);
                piece->value98 = 0.5f;
            }
            player->piece1064 = piece;
        }
        piece = player->piece1068;
        if (piece->value222 != count % 10 + 0x7F) {
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->stateA4 = 1;
            }
            pos.x = 66.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 15);
            if (piece != NULL) {
                fn_8010EC3C(piece, 1);
                piece->value98 = 0.5f;
            }
            player->piece1068 = piece;
        }
        break;
    case 0x55:
        fn_80129D10(0, 0x3C);
        G->valueFC += 20;
        G->flagsF4 |= 8;
        if (G->valueFC > 99) {
            G->valueFC = 99;
        }
        count = G->valueFC;
        piece = player->piece1074;
        if (piece == NULL) {
            pos.x = 100.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(0x4F, 8, &pos, 15);
            if (piece != NULL) {
                piece->value98 = 0.7f;
                fn_8010EC3C(piece, 1);
            }
            player->piece1074 = piece;
        }
        piece = player->piece1078;
        if (piece != NULL) {
            if (piece->value222 != count / 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 92.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                player->piece1078 = piece;
            }
        } else {
            pos.x = 92.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
            if (piece != NULL) {
                fn_8010EC3C(piece, 1);
                piece->value98 = 0.5f;
            }
            player->piece1078 = piece;
        }
        piece = player->piece107C;
        if (piece != NULL) {
            if (piece->value222 != count % 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 108.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                player->piece107C = piece;
            }
        } else {
            pos.x = 108.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
            if (piece != NULL) {
                fn_8010EC3C(piece, 1);
                piece->value98 = 0.5f;
            }
            player->piece107C = piece;
        }
        break;
    case 0x56:
        fn_80129D10(0, 0x1F);
        G->valueFE += 20;
        G->flagsF4 |= 0x2000;
        if (G->valueFE > 99) {
            G->valueFE = 99;
        }
        count = G->valueFE;
        piece = player->piece1080;
        if (piece == NULL) {
            pos.x = 132.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(0x4A, 8, &pos, 15);
            if (piece != NULL) {
                piece->value98 = 0.7f;
                fn_8010EC3C(piece, 1);
            }
            player->piece1080 = piece;
        }
        piece = player->piece1084;
        if (piece != NULL) {
            if (piece->value222 != count / 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 124.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                player->piece1084 = piece;
            }
        } else {
            pos.x = 124.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
            if (piece != NULL) {
                fn_8010EC3C(piece, 1);
                piece->value98 = 0.5f;
            }
            player->piece1084 = piece;
        }
        piece = player->piece1088;
        if (piece != NULL) {
            if (piece->value222 != count % 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 140.0f;
                pos.y = 426.0f;
                piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                player->piece1088 = piece;
            }
        } else {
            pos.x = 140.0f;
            pos.y = 426.0f;
            pos.z = 0.0f;
            piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
            if (piece != NULL) {
                fn_8010EC3C(piece, 1);
                piece->value98 = 0.5f;
            }
            player->piece1088 = piece;
        }
        break;
    }
    fn_800F93F8(amount);
}
