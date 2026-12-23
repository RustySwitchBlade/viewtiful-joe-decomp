#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 state94;
    u8 state95;
    u8 pad96[0xF4 - 0x96];
    f32 valueF4;
    u8 padF8[0x15B - 0xF8];
    u8 mode15B;
    u8 pad15C[0x174 - 0x15C];
    u32 flags174;
    u8 pad178[0x260 - 0x178];
    f32 value260;
    u8 pad264[0x2D4 - 0x264];
    f32 value2D4;
    u8 pad2D8[0x2E0 - 0x2D8];
    f32 value2E0;
    u8 pad2E4[0x2FC - 0x2E4];
    u32 flags2FC;
    u8 pad300[0x794 - 0x300];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x10C4 - 0x7F4];
    GameVec3 vector10C4;
    u8 pad10D0;
    u8 value10D1;
    u8 pad10D2[0x10D8 - 0x10D2];
    f32 value10D8;
    u8 pad10DC[0x10E4 - 0x10DC];
    u8 value10E4;
    u8 pad10E5[0x1100 - 0x10E5];
    f32 value1100;
} Player;

extern u32 lbl_8026E954[];
extern void (*lbl_802268E8[])(Player *);
extern u8 lbl_80226A60[];
extern u8 lbl_80226A98[];
extern u8 lbl_80226B08[];
extern u8 lbl_80226B40[];
extern u8 lbl_80226B78[];
extern u8 lbl_80226BB0[];
extern u8 lbl_80226BE8[];
extern u8 lbl_80226FD8[];
extern u8 lbl_80227048[];
extern u8 lbl_80227080[];
extern u8 lbl_802270B8[];

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800A28EC(Player *, s32);
void fn_800DD4C4(Player *);
void fn_800DD9A0(Player *, void *);
f32 fn_800E9F74(f32 value, int mode);
void fn_800F9D48(void *);
void fn_8019D768(GameVec3, GameVec3 *);

/* Update step of the player; does nothing while Game+0xA80 has 0x02000000. While mode15B is 0 it applies the
   vertical speed value7EC (limits the fall speed, caps the height at value2E0, lands at value2D4) unless flags7A8
   has 0x20, and then calls the handler for kind90; mode15B 2 calls fn_800A28EC instead. In every mode it then
   passes the player to fn_800DD9A0 with the tables its state calls for, and to fn_800DD4C4. */
void fn_8010D424(s32 arg0)
{
    Player *player = (Player *)&lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    f32 step = dt * player->value1100;

    if (lbl_803381B0->flagsA80 & 0x02000000) {
        return;
    }
    if (arg0) {
        player->flags8C |= 0x400000;
    } else {
        player->flags8C &= ~0x400000;
    }
    if (lbl_803381B0->value52430 == 0) {
        player->mode15B = 0;
    }
    if (player->mode15B == 0) {
        if (!(player->flags7A8 & 0x20)) {
            player->flags174 &= ~0x300000;
            if (player->state7E7) {
                f32 limit = player->value2E0 - 45.0f;

                if (player->position60.y > limit) {
                    player->flags174 |= 0x200000;
                    player->value260 = limit;
                    player->position60.y = limit;
                }
            } else {
                if (player->position60.y > player->value2E0) {
                    player->flags174 |= 0x200000;
                    player->value260 = player->value2E0;
                    player->position60.y = player->value2E0;
                }
            }
            if (lbl_803381B0->resetArea[0x80] == 8 && player->value7EC < 0.0f) {
                if ((lbl_803381B0->flagsA70 & 0x08000000) || (lbl_8026E954[0] & 0x0C040004)) {
                    player->value7EC -= step * 1.8f;
                } else if (player->value10E4 == 0) {
                    player->value7EC -= step * 1.8f;
                } else if (lbl_803381B0->flagsAA4 & 0x08000000) {
                    if (player->kind90 == 1 && player->state91 == 2) {
                        player->value7EC -= step * 0.9f;
                    } else if (player->kind90 == 1 && player->state91 == 0xC) {
                        player->value7EC -= step * 0.9f;
                    } else if (player->kind90 == 1 && player->state91 == 0xF) {
                        player->value7EC -= step * 0.9f;
                    } else {
                        player->value7EC -= step * 1.8f;
                    }
                } else {
                    if (player->kind90 == 1 && player->state91 == 2) {
                        player->value7EC -= step * 0.59999996f;
                    } else if (player->kind90 == 1 && player->state91 == 0xC) {
                        player->value7EC -= step * 0.59999996f;
                    } else if (player->kind90 == 1 && player->state91 == 0xF) {
                        player->value7EC -= step * 0.59999996f;
                    } else {
                        player->value7EC -= step * 1.8f * 0.5f;
                    }
                }
            } else {
                player->value7EC -= step * 1.8f;
            }
            if (player->flags174 & 0x400) {
                player->value7EC -= step * 0.35999998f;
            }
            if (player->flags174 & 0x200) {
                player->value7EC += step * 0.27f;
                if (player->value7EC < -4.4f) {
                    player->value7EC = -4.4f;
                }
            } else if (lbl_803381B0->resetArea[0x80] == 8) {
                if ((lbl_803381B0->flagsA70 & 0x08000000) || (lbl_8026E954[0] & 0x0C040004)) {
                    if (player->value7EC < -22.0f) {
                        player->value7EC = -22.0f;
                    }
                } else if (player->value10E4 == 0) {
                    if (player->value7EC < -22.0f) {
                        player->value7EC = -22.0f;
                    }
                } else {
                    if (player->value7EC < -11.0f) {
                        player->value7EC = -11.0f;
                    }
                }
            } else {
                if (player->value7EC < -22.0f) {
                    player->value7EC = -22.0f;
                }
            }
            player->position60.y += player->value7EC * step;
            if (!(player->kind90 == 1 && player->state91 == 0xC)) {
                player->flags7A8 &= ~0x40;
            }
            if (player->position60.y < player->value2D4) {
                if (player->value7EC <= 0.0f ? (!(player->flags7A8 & 0x40) || (player->flags2FC & 0xFF000000) != 0x7F000000)
                                             : (player->flags2FC & 0xFF000000) != 0x7F000000) {
                    player->flags174 |= 0x100000;
                    player->flags7A8 &= ~0x40;
                    player->value260 = player->value2D4;
                    player->flags7E8 = 0;
                    player->value7EC = 0.0f;
                    player->position60.y = player->value2D4;
                    player->value7F0 = 0.0f;
                    player->state7E7 = 0;
                }
            }
        }
        lbl_802268E8[player->kind90](player);
        if (player->value10D8 > 0.0f) {
            player->value10D8 = fn_800E9F74(player->value10D8 + dt, 2);
        }
        if (player->value10D8 > 30.0f) {
            fn_800F9D48(player);
            player->value10D8 = 0.0f;
        }
        if (player->flags7A8 & 1) {
            player->position60.x = 0.0f;
        }
    } else if (player->mode15B == 2) {
        fn_800A28EC(player, 0);
    }
    player->vector10C4.x = 0.0f;
    player->vector10C4.y = 140.0f;
    player->vector10C4.z = 0.0f;
    fn_800067D0(player->group794, player->flags8C & 0x80000, &player->position60, &player->rotation6C,
                &player->vector10C4, &player->vector10C4, NULL, 0);
    fn_8019D768(player->vector10C4, &player->vector10C4);
    if (!(player->flags7A8 & 0x10) && player->state95 != 3) {
        if (player->state95 == 2) {
            fn_800DD9A0(player, lbl_80227048);
            fn_800DD9A0(player, lbl_80227080);
            fn_800DD9A0(player, lbl_802270B8);
            fn_800DD9A0(player, lbl_80226FD8);
        } else {
            if ((player->kind90 == 1 && player->state91 == 5) || (player->kind90 == 1 && player->state91 == 0xA)) {
                fn_800DD9A0(player, lbl_80226A98);
            } else {
                fn_800DD9A0(player, lbl_80226A60);
                fn_800DD9A0(player, lbl_80226B40);
                fn_800DD9A0(player, lbl_80226B78);
            }
            if (!(player->kind90 == 1 && player->state91 == 6)) {
                fn_800DD9A0(player, lbl_80226B08);
                if (player->kind90 == 1 && player->state91 == 1) {
                    u32 frame = player->valueF4;

                    if (frame >= 12 && frame <= 32) {
                        fn_800DD9A0(player, lbl_80226BE8);
                    }
                    if ((frame >= 33 && frame <= 70) || frame <= 11) {
                        fn_800DD9A0(player, lbl_80226BB0);
                    }
                } else if (player->kind90 == 1 && player->state91 == 4) {
                    switch (player->value10D1 & 3) {
                    case 0:
                    case 2:
                        fn_800DD9A0(player, lbl_80226BB0);
                        break;
                    case 1:
                    case 3:
                        fn_800DD9A0(player, lbl_80226BE8);
                        break;
                    }
                } else if ((player->kind90 == 1 && player->state91 == 0xA) || (player->kind90 == 1 && player->state91 == 0x10) ||
                           (player->kind90 == 1 && player->state91 == 0x14)) {
                    fn_800DD9A0(player, lbl_80226BE8);
                } else {
                    fn_800DD9A0(player, lbl_80226BE8);
                    fn_800DD9A0(player, lbl_80226BB0);
                }
            }
        }
    }
    if (player->kind90 == 2 && player->state91 == 3 && player->state92 <= 1) {
        lbl_803381B0->flagsAA8 |= 0x40000000;
    } else {
        lbl_803381B0->flagsAA8 &= ~0x40000000;
    }
    fn_800DD4C4(player);
}
