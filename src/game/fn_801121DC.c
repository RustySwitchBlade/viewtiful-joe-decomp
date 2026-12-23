#include "game.h"
#include "game_entity.h"

/* The controller fn_80111F18 passes in. */
typedef struct Controller {
    u8 pad0[0x92];
    u8 state92;
} Controller;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x184 - 0x90];
    GameVec3 position184;
    u8 pad190[0x2D4 - 0x190];
    f32 value2D4;
    u8 pad2D8[0x2E0 - 0x2D8];
    f32 value2E0;
    u8 pad2E4[0x774 - 0x2E4];
    GameWorldObject *object774;
    u8 pad778[0x7EC - 0x778];
    f32 value7EC;
    u8 pad7F0[0x1100 - 0x7F0];
    f32 value1100;
} Player;

int fn_800E348C(Player *, int, int, int, int);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_80129D10(s32, s32);
u32 fn_8019D630(void);

/* Moves the player in x from -300 to 0 and returns 1 once he is at 0 and his y equals value2D4. value7EC, his vertical
   speed, starts at 12; each call adds to it while fn_8010D424 lowers it. state92 says how far the controller is. */
s32 fn_801121DC(Controller *controller)
{
    Player *player = (Player *)&lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * player->value1100;

    switch (controller->state92) {
    case 0:
        lbl_803381B0->flagsA80 &= ~0x000C0000;
        lbl_803381B0->flagsA80 &= ~0x03000000;
        fn_800FE8C0(player, 6, 0);
        fn_800E348C(player, 6, 0, 0, 0);
        player->position184.x = -300.0f;
        player->value7EC = 12.0f;
        if (fn_8019D630() & 1) {
            fn_80129D10(0, 0xD);
        } else {
            fn_80129D10(0, 0xE);
        }
        fn_80129D10(0, 0x45);
        player->object774->flagsD0 &= ~0x1000;
        player->flags8C |= 0x4000;
        controller->state92++;
        /* fall through */
    case 1:
        if (player->value7EC < 0.0f) {
            player->flags8C |= 0x2000;
            controller->state92++;
        }
        break;
    case 2:
        if (player->position184.y == player->value2D4) {
            fn_80129D10(0, 0x5A);
            controller->state92++;
        }
        break;
    }
    if (player->value7EC < 0.0f) {
        player->value7EC += step * 1.4f;
    } else {
        player->flags8C |= 0x2000;
        player->value7EC += step * 1.4f;
    }
    player->value2E0 = player->position184.y + 500.0f;
    player->position184.x += step * 5.0f;
    if (player->position184.x > 0.0f) {
        player->position184.x = 0.0f;
        if (player->position184.y == player->value2D4) {
            fn_800FE8C0(player, 1, 0);
            return 1;
        }
    }
    return 0;
}
