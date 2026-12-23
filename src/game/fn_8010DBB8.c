#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x94];
    u8 state94;
    u8 state95;
    u8 pad96[0xE4 - 0x96];
    void *tableE4;
    u8 padE8[0x17C - 0xE8];
    u32 flags17C;
    u8 pad180[0x2E8 - 0x180];
    f32 value2E8;
    u8 pad2EC[0x794 - 0x2EC];
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0xFA8 - 0x7AC];
    s32 valueFA8;
    u8 padFAC[0x10E4 - 0xFAC];
    u8 value10E4;
    u8 pad10E5[0x2904 - 0x10E5];
    s32 value2904;
} Player;

/* Fields of Game; game.h names only modeC8C. */
typedef struct GameView {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xC8C - 0x161];
    u8 modeC8C;
    u8 valueC8D;
    u8 padC8E[0x52432 - 0xC8E];
    u8 value52432;
} GameView;

#define G ((GameView *)lbl_803381B0)

extern u8 lbl_80226340[];
extern u8 lbl_802268C0[];
extern u8 lbl_80226AD0[];
extern u8 lbl_80227010[];

void fn_800DD9A0(Player *, void *);
void fn_800DFFE0(Player *, void *, int, f32);
int fn_800E348C(Player *, int, int, int, int);
void fn_800EA618(void *, Player *, int);
u8 *fn_800F47C8(int, int, int, int, int, f32, f32, f32, f32, int, u8);
void fn_800FD5D8(Player *);
void fn_800FE184(void);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
void fn_8010EDCC(Player *);
void fn_8010F614(Player *, s32, s32, s32);
void fn_801A8D30(Player *, f32);

/* Sets up the player's starting state from Game+0xD4, 0x160 and 0xC8C: resets a few fields, picks state95
   (2 or 3 for two values of Game+0xC8C), then creates the display pieces (fn_8010EDCC, not for state95 3) and
   calls fn_800FE8C0 with the pair that state94 and state95 call for. */
void fn_8010DBB8(Player *player)
{
    if (lbl_803381B0->unkD4.word & 0x10000000) {
        lbl_803381B0->flags574 |= 0x20000000;
    } else {
        lbl_803381B0->flags574 &= ~0x20000000;
    }
    G->flagsF4 |= 0x60;
    player->flags7A8 = 1;
    player->valueFA8 = 0;
    player->value2E8 = 100.0f;
    player->value2904 = -1;
    fn_800FE184();
    fn_800FE634(player, 0);
    player->value10E4 = 1;
    player->tableE4 = lbl_80226340;
    fn_800FD5D8(player);
    if (G->modeC8C == 2 && G->valueC8D == 0) {
        player->state95 = 2;
    }
    if (G->modeC8C == 8) {
        player->state95 = 3;
    }
    if (player->state94 == 0 && !(lbl_803381B0->flagsA70 & 0x8000)) {
        fn_800DFFE0(player, lbl_802268C0, 2, 30.0f);
    }
    if (player->state94 == 4) {
        s8 mode;

        if (player->state95 == 3) {
            fn_800FE8C0(player, 1, 0x1C);
        } else {
            fn_8010EDCC(player);
            fn_800DD9A0(player, lbl_80226AD0);
            fn_801A8D30(player, 1.15f);
            fn_800FE8C0(player, 1, 0);
        }
        player->flags17C &= ~0xC00000;
        player->flags17C &= ~0x1F8000;
        mode = G->value160;
        if (mode == 0) {
            player->flags17C |= 0x40000;
        } else if (mode == 6) {
            player->flags17C |= 0x20000;
        } else if (mode == 7) {
            player->flags17C |= 0x8000;
        } else if (mode == 8) {
            player->flags17C |= 0x10000;
        }
        fn_800E348C(player, 0, 0, 0x80000011, 0);
    } else {
        if (player->state95 != 3) {
            fn_8010EDCC(player);
        }
        player->flags17C &= ~0x400;
        if (player->state95 == 3) {
            fn_8010F614(player, 0, 0, 0);
            player->state95 = 3;
            fn_800E348C(player, 0, 0, 0x80000011, 0);
            fn_800FE8C0(player, 1, 0x1C);
        } else if (player->state95 == 2) {
            u8 *object = fn_800F47C8(-1, 7, 8, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, player->group794);

            if (object != NULL) {
                fn_800EA618(object + 0x250, player, 1);
            }
            fn_800DD9A0(player, lbl_80227010);
            fn_800FE8C0(player, 1, 0x17);
            if (G->value160 == 8) {
                G->value52432 = 0;
            }
        } else {
            fn_800DD9A0(player, lbl_80226AD0);
            fn_801A8D30(player, 1.15f);
            fn_8010F614(player, 0, 0, 0);
            fn_800E348C(player, 0, 0, 0x80000011, 0);
            fn_800FE8C0(player, 1, 0);
        }
    }
}
