#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xF4 - 0x93];
    f32 valueF4;
    u8 padF8[0x7E7 - 0xF8];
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
    u8 pad1100[0x28A0 - 0x1100];
    f32 value28A0;
    s16 value28A4;
    u8 value28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    s16 value28F6;
} Player;

void fn_800D73B8(s32);
s32 fn_800E348C(Player *, s32, s32, s32, s32);
s32 fn_800E36CC(Player *);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_80129D10(s32, s32);

/* Handler for the player's state92 steps 0 to 2: step 0 starts animation 10 and resets a group of the player's fields,
   step 1 waits until valueF4 reaches 14, and step 2 starts animation 0x47 and sets the player's new state. */
void fn_8010D06C(Player *player)
{
    switch (player->state92) {
    case 0:
        fn_80129D10(0, 0x19);
        fn_800E348C(player, 10, 0, 1, 1);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        fn_800D73B8(0);
        player->flags7E8 = 0;
        player->value7EC = 0.0f;
        player->value7F0 = 0.0f;
        player->state7E7 = 0;
        player->value10FC = 0;
        player->value10FE = 0;
        player->value10D2 = 0;
        player->value10D4 = 0;
        player->value10D8 = 0.0f;
        player->value28A4 = 0;
        player->value28A6 = 0;
        player->value28A0 = 1.0f;
        player->value28A7 = 0;
        player->value830 = 0;
        player->state92++;
        /* fall through */
    case 1:
        fn_800E36CC(player);
        if (player->valueF4 >= 14.0f) {
            player->state92++;
        }
        break;
    case 2:
        fn_800E348C(player, 0x47, 5, 0x80000010, 2);
        player->value830 = 0;
        fn_800FE8C0(player, 2, 6);
        break;
    }
}
