#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x7EC - 0x93];
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x830 - 0x7F4];
    u8 value830;
    u8 pad831[0x10D2 - 0x831];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[0x10D8 - 0x10D6];
    f32 value10D8;
    u8 pad10DC[0x10FC - 0x10DC];
    s16 value10FC;
    s16 value10FE;
    f32 value1100;
    u8 pad1104[0x28A0 - 0x1104];
    f32 value28A0;
    s16 value28A4;
    u8 value28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    s16 value28F6;
} Player;

void fn_800D73B8(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FE634(Player *, s32);
void fn_800FE8D8(Player *, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);

/* Two-step handler on state92. Step 0 calls fn_800E348C with 0xB and resets the player's fields; step 1 sets value7EC,
   waits for fn_800E36CC and then calls fn_800FE8D8(player, 1, 0xF, 0, 1). */
void fn_8010BEC0(Player *player)
{
    f32 dt = lbl_803381B0->value52484 * player->value1100;

    switch (player->state92) {
    case 0:
        fn_80129D10(0, 0x1B);
        fn_800E348C(player, 0xB, 0, 1, 1);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        fn_800D73B8(0);
        player->value7EC = 0.0f;
        player->value7F0 = 0.0f;
        player->value10FC = 0;
        player->value10FE = 0;
        player->value10D2 = 0;
        player->value10D4 = 0;
        player->value10D8 = 0.0f;
        player->value28A4 = 0;
        player->value28A6 = 0;
        player->value28A0 = 1.0f;
        player->value28A7 = 0;
        player->value830 = 0x80;
        lbl_803381B0->flagsA78 &= ~0x40000000;
        lbl_803381B0->flagsA80 &= ~0x10000000;
        player->state92 = 1;
        player->flags8C &= ~0x2000000;
        /* fall through */
    case 1:
        player->value7EC = dt * 1.8f;
        if (fn_800E36CC(player)) {
            player->value830 = 0;
            fn_800FE8D8(player, 1, 0xF, 0, 1);
        }
        break;
    }
}
