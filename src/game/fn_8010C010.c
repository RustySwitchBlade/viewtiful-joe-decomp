#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 state93;
    u8 state94;
    u8 pad95[0x2D4 - 0x95];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7B4 - 0x7AC];
    f32 value7B4;
    u8 pad7B8[0x7E7 - 0x7B8];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x820 - 0x7F4];
    GameVec3 target820;
    u8 pad82C[0x830 - 0x82C];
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
    u8 pad111E[0x28A0 - 0x111E];
    f32 value28A0;
    s16 value28A4;
    u8 value28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    s16 value28F6;
} Player;

/* flagsF4 is not named in game.h. */
typedef struct GameView {
    u8 pad0[0xF4];
    u32 flagsF4;
} GameView;

#define G ((GameView *)lbl_803381B0)

void fn_800D73B8(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE634(Player *, s32);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8019BF80(s32);

/* Handler for the player's state92 steps 0 to 5. Step 0 sets angle2EC to pi or 0 from the z order of position60
   and target820; step 3 ends in a new state, or goes on once position60.y is down to referenceY, state7E7 is 0 and
   value7EC is not above 0; step 5 sets another new state. Unless step 3 returned early, every call then turns
   rotation6C.y towards angle2EC and raises value7B4 towards 0, passing it to fn_800FE808 with angle2EC. */
void fn_8010C010(Player *player)
{
    f32 dt = lbl_803381B0->value52484 * player->value1100;

    switch (player->state92) {
    case 0:
        fn_80129D10(0, 0x1B);
        fn_800E348C(player, 0x45, 0, 4, 1);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        fn_800D73B8(0);
        if (player->position60.z >= player->target820.z) {
            player->angle2EC = 3.1415927f;
        } else {
            player->angle2EC = 0.0f;
        }
        player->flags7E8 = 0x80000100;
        player->value7EC = 13.0f;
        player->state7E7 = 1;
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
        player->value7B4 = -12.0f;
        fn_8019BF80(10);
        player->flags8C &= ~0x2000000;
        player->state92++;
        /* fall through */
    case 1:
        player->value7EC += dt * 0.9f;
        if (fn_800E36CC(player)) {
            player->state92++;
        }
        break;
    case 2:
        fn_800E348C(player, 0x46, 0, 4, 1);
        player->state92++;
        /* fall through */
    case 3:
        fn_800E36CC(player);
        if ((G->flagsF4 & 0x800) && (lbl_803381B0->flagsAA4 & 0x800000) &&
            player->position60.y <= player->referenceY + 50.0f) {
            fn_800FE8C0(player, 1, 0x1D);
            return;
        }
        if (player->position60.y <= player->referenceY && player->state7E7 == 0 && player->value7EC <= 0.0f) {
            if (player->state94 == 4) {
                fn_8019BF80(8);
            }
            player->state92++;
        }
        break;
    case 4:
        fn_80129D10(0, 0x4B);
        fn_800E348C(player, 0x38, 0, 4, 1);
        player->state92++;
        /* fall through */
    case 5:
        if (fn_800E36CC(player)) {
            player->value111A = 0xB4;
            player->value111C = 0;
            player->flags7A8 |= 0x10000000;
            player->flags8C |= 0x10;
            player->flags8C &= ~0x700;
            player->flags7A8 |= 0x10;
            fn_800FE8C0(player, 1, 0x16);
        }
        break;
    }
    player->rotation6C.y += fn_800E93E8(player->rotation6C.y, player->angle2EC, dt * 1.2566371f);
    while (player->rotation6C.y >= 3.1415927f) {
        player->rotation6C.y -= 6.2831855f;
    }
    while (player->rotation6C.y <= -3.1415927f) {
        player->rotation6C.y += 6.2831855f;
    }
    player->value7B4 += dt * 0.2f;
    if (player->value7B4 > 0.0f) {
        player->value7B4 = 0.0f;
    }
    fn_800FE808(player, player->value7B4 * dt, player->angle2EC);
}
