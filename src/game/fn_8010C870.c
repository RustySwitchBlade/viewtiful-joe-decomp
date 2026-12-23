#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x6C];
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x2EC - 0x93];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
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
    u8 pad1104[0x111A - 0x1104];
    s16 value111A;
    s16 value111C;
    u8 pad111E[0x28F6 - 0x111E];
    s16 value28F6;
} Player;

void fn_800D73B8(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
void fn_8010C714(Player *, s32);
s32 fn_80129D10(s32, s32);
u32 fn_8019D630(void);

/* Two-step handler on state92. Step 0 calls fn_80129D10 with 0x26 and one of 0x17, 0x18 and 0x19 at random, resets the
   player's fields and calls fn_8010C714 with a random id from 0xC6 to 0xC9; step 1 waits for fn_800E36CC, sets
   value111A and flags and calls fn_800FE8C0(player, 1, 0x17). value7EC is set again on every call. */
void fn_8010C870(Player *player)
{
    f32 dt = lbl_803381B0->value52484 * player->value1100;

    switch (player->state92) {
    case 0:
        fn_80129D10(1, 0x26);
        switch ((s32)(fn_8019D630() & 3)) {
        case 0:
            fn_80129D10(1, 0x17);
            break;
        case 1:
            fn_80129D10(1, 0x18);
            break;
        case 2:
            fn_80129D10(1, 0x19);
            break;
        case 3:
            fn_80129D10(1, 0x17);
            break;
        }
        fn_800E348C(player, 0xA, 0, 1, 1);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        fn_800D73B8(0);
        player->flags7E8 = 0;
        player->state7E7 = 0;
        player->value7EC = 0.0f;
        player->value7F0 = 0.0f;
        player->value10FC = 0;
        player->value10FE = 0;
        player->value10D2 = 0;
        player->value10D4 = 0;
        player->value10D8 = 0.0f;
        player->value830 = 0x80;
        player->rotation6C.x = 0.0f;
        player->rotation6C.y = player->angle2EC = 0.0f;
        fn_8010C714(player, (fn_8019D630() & 3) + 0xC6);
        player->flags8C &= ~0x2000000;
        player->state92++;
        /* fall through */
    case 1:
        if (fn_800E36CC(player)) {
            player->value830 = 0;
            player->value111A = 0xB4;
            player->value111C = 0;
            player->flags7A8 |= 0x10000000;
            player->flags8C |= 0x10;
            player->flags8C &= ~0x700;
            player->flags7A8 |= 0x10;
            fn_800FE8C0(player, 1, 0x17);
        }
        break;
    }
    player->value7EC = dt * 1.8f;
}
