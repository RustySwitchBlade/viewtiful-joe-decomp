#include "game.h"

/* The object fn_800C503C returns. */
typedef struct Piece {
    u8 pad0[0x98];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA4 - 0xA0];
    u8 valueA4;
    u8 padA5[0xC9 - 0xA5];
    u8 valueC9;
    u8 padCA[0xD0 - 0xCA];
    u32 flagsD0;
    u8 padD4[0x238 - 0xD4];
    f32 value238;
} Piece;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 state93;
    u8 kind94;
    u8 value95;
    u8 pad96[0xA4 - 0x96];
    f32 timerA4;
    f32 timerA8;
    u8 padAC[0x2D4 - 0xAC];
    f32 value2D4;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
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
    u8 pad831[0x108C - 0x831];
    Piece *piece108C;
    u8 pad1090[0x10D2 - 0x1090];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[0x10D8 - 0x10D6];
    f32 value10D8;
    u8 pad10DC[0x10E4 - 0x10DC];
    u8 value10E4;
    u8 pad10E5[0x10FC - 0x10E5];
    s16 value10FC;
    s16 value10FE;
    f32 value1100;
    u8 pad1104[0x111A - 0x1104];
    s16 value111A;
    s16 value111C;
    u8 pad111E[0x112A - 0x111E];
    s16 value112A;
    u8 pad112C[0x28A0 - 0x112C];
    f32 value28A0;
    s16 value28A4;
    u8 value28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    s16 value28F6;
} Player;

/* Words of Game that game.h does not name. */
typedef struct GameView {
    u8 pad0[0xE0];
    s16 valueE0;
    s16 valueE2;
    s16 valueE4;
    s16 valueE6;
    u8 padE8[0xF4 - 0xE8];
    u32 flagsF4;
} GameView;

#define G ((GameView *)lbl_803381B0)

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
s32 fn_800C3358(Piece *piece, s32 id);
Piece *fn_800C503C(s32 type, s32 tag, u32 owner, s32 slot);
s32 fn_800E348C(Player *, s32, s32, s32, s32);
s32 fn_800E36CC(Player *);
f32 fn_800E91BC(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800F93F8(s32);
s32 fn_800FE1AC(Player *, s32);
void fn_800FE634(Player *, s32);
void fn_800FE808(Player *, f32 speed, f32 angle);
void fn_800FE8C0(Player *, s32, s32);
void fn_8010F5F8(Player *player);
void fn_8010F73C(Player *player, s32 arm, s32 leg);
s32 fn_80129D10(s32, s32);
void fn_8019BF80(s32);

/* Handler for the player's state92 steps 0 to 9: turns the player towards angle2EC (steps 0 to 5) or
   towards Game+0x19E8 (step 9), spawns 0x1E4 pieces, and in step 9 calls fn_800F93F8 until Game+0xE4
   reaches Game+0xE6. It does nothing but set a Game+0xA70 flag while Game+0xF4 lacks 0x4000. */
void fn_8010DFD4(Player *player)
{
    f32 dt = lbl_803381B0->value52484;
    f32 step = dt * player->value1100;
    Piece *piece;

    if (!(G->flagsF4 & 0x4000)) {
        lbl_803381B0->flagsA70 |= 0x4000;
        return;
    }
    switch (player->state92) {
    case 0:
        fn_80129D10(0, 0x1B);
        fn_800E348C(player, 0x45, 0, 4, 1);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        if (player->position60.z >= player->target820.z) {
            player->angle2EC = 3.1415927f;
        } else {
            player->angle2EC = 0.0f;
        }
        player->flags7E8 = 0x80000100;
        player->value7EC = 13.0f;
        player->value7F0 = 0.0f;
        player->state7E7 = 1;
        player->value10D8 = 0.0f;
        player->value10FC = 0;
        player->value10FE = 0;
        player->value10D2 = 0;
        player->value10D4 = 0;
        player->value28A0 = 1.0f;
        player->value28A4 = 0;
        player->value28A6 = 0;
        player->value28A7 = 0;
        player->value830 = 0x80;
        player->value7B4 = -12.0f;
        fn_8019BF80(10);
        if (player->kind94 != 4 && player->value95 == 2) {
            player->state92 = 6;
            break;
        }
        player->state92++;
        /* fall through */
    case 1:
        player->value7EC += step * 0.9f;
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
        if (player->position60.y <= player->value2D4 && player->state7E7 == 0 && player->value7EC <= 0.0f) {
            player->state92++;
        }
        break;
    case 4:
        fn_800E348C(player, 0x38, 0, 4, 1);
        fn_80129D10(0, 0x4B);
        player->state92++;
        /* fall through */
    case 5:
        if (fn_800E36CC(player)) {
            player->state92++;
        }
        break;
    case 6:
        G->valueE0 = G->valueE2;
        player->value112A = 0;
        fn_800FE1AC(player, 1);
        if (player->value10E4 != 0) {
            fn_800E348C(player, 0x4E, 0, 0, 2);
        } else {
            fn_800E348C(player, 0x39, 0, 0, 2);
        }
        if (player->kind94 != 4 && player->value95 == 2) {
            fn_8010F5F8(player);
        } else {
            fn_8010F73C(player, 11, 8);
        }
        fn_80129D10(0, 0x23);
        piece = player->piece108C;
        if (piece != NULL && fn_800C3358(piece, 0x4B)) {
            piece->valueC9 = 1;
            piece->valueA4 = 1;
        }
        player->piece108C = NULL;
        player->state93 = 0;
        player->timerA8 = 10.0f;
        player->state92++;
        /* fall through */
    case 7:
        player->timerA8 += step;
        if (player->timerA8 > 3.0f) {
            piece = fn_800C503C(0x1E4, 1, player->value84, player->state93);
            if (piece != NULL) {
                piece->flagsD0 |= 0x2008;
                piece->value98 = 0.3f;
                piece->value9C = 0.1f;
            }
            player->state93++;
            if (player->state93 > 19) {
                player->state93 = 0;
            }
            player->timerA8 = 0.0f;
        }
        if (fn_800E36CC(player)) {
            if (player->kind94 != 4 && player->value95 == 2) {
                fn_8010F5F8(player);
            } else {
                fn_8010F73C(player, 10, 7);
            }
            player->state92++;
        }
        break;
    case 8:
        fn_800E348C(player, 0x2C, 0, 0, 2);
        if (player->kind94 != 4 && player->value95 == 2) {
            fn_8010F5F8(player);
        } else {
            fn_8010F73C(player, 10, 9);
        }
        G->valueE4 = 0;
        fn_80129D10(0, 0x58);
        fn_80129D10(0, 0x67);
        player->timerA4 = 0.0f;
        player->state92++;
        /* fall through */
    case 9: {
        GameVec3 position;
        GameVec3 rotation;
        f32 angle;

        fn_800E36CC(player);
        fn_800067D0(player->group794, player->flags8C & 0x80000, &player->position60, &player->rotation6C, NULL,
                    &position, &rotation, 0);
        angle = fn_800E91BC(&position, &lbl_803381B0->position19E8);
        player->rotation6C.y += fn_800E93E8(rotation.y, angle, step * 0.41887903f);
        while (player->rotation6C.y >= 3.1415927f) player->rotation6C.y -= 6.2831855f;
        while (player->rotation6C.y <= -3.1415927f) player->rotation6C.y += 6.2831855f;
        player->timerA4 += step;
        if (player->timerA4 == 11.0f) {
            piece = fn_800C503C(0x1E4, 1, player->value84, 7);
            if (piece != NULL) {
                piece->flagsD0 |= 0x2008;
                piece->value238 = 10.0f;
                piece->value98 = 0.6f;
                piece->value9C = 0.45f;
            }
        }
        if (G->valueE4 < G->valueE6) {
            fn_800F93F8(1);
        }
        if (player->timerA4 > 30.0f && G->valueE4 >= G->valueE6) {
            player->value830 = 0;
            lbl_803381B0->flagsAA4 &= ~0x200000;
            G->flagsF4 &= ~0x4000;
            player->value111A = 120;
            player->value111C = 190;
            player->flags7A8 |= 0x10000010;
            if (player->value95 == 2) {
                fn_800FE8C0(player, 1, 0x17);
            } else {
                fn_800FE8C0(player, 1, 0);
            }
        }
        break;
    }
    }
    if (player->kind94 != 4 && player->value95 == 2) {
        player->value7EC = dt * 1.8f;
    }
    if (player->state92 <= 5) {
        player->rotation6C.y += fn_800E93E8(player->rotation6C.y, player->angle2EC, step * 1.2566371f);
        while (player->rotation6C.y >= 3.1415927f) player->rotation6C.y -= 6.2831855f;
        while (player->rotation6C.y <= -3.1415927f) player->rotation6C.y += 6.2831855f;
        player->value7B4 += step * 0.2f;
        if (player->value7B4 > 0.0f) {
            player->value7B4 = 0.0f;
        }
        fn_800FE808(player, player->value7B4 * step, player->angle2EC);
    }
}
