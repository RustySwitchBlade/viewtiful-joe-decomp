#include "game.h"

/* The fields of the object passed in, by offset. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    s16 timer9E;
    u8 padA0[0x198 - 0xA0];
    s32 handle198;
    u8 pad19C[0x1A0 - 0x19C];
    s16 step1A0;
} Controller;

/* The player fields this function touches, by offset. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x2C4 - 0x6C];
    u32 flags2C4;
    u8 pad2C8[0x7EC - 0x2C8];
    f32 value7EC;
    u8 pad7F0[0x1124 - 0x7F0];
    f32 value1124;
} Player;

/* The words of Game this function touches, by offset; game.h names only some of them. */
typedef struct {
    Player *player0;
    u8 pad4[0xE4 - 0x4];
    s16 valueE4;
    u8 padE6[0xF2 - 0xE6];
    s16 valueF2;
    u8 padF4[0xA70 - 0xF4];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xA80 - 0xA78];
    u32 flagsA80;
    u8 padA84[0xA88 - 0xA84];
    u32 flagsA88;
    u32 flagsA8C;
    u8 padA90[0xA98 - 0xA90];
    u32 flagsA98;
    u32 flagsA9C;
    u8 padAA0[0x1AF4 - 0xAA0];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    f32 value1B0C;
    f32 value1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0x52478 - 0x1B28];
    f32 value52478;
} GameWords;

#define GAME ((GameWords *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_800054D8(void);
void fn_8009FEC0(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FC5E0(s32);
void fn_800FE8C0(void *, s32, s32);
s32 fn_80110EFC(Player *);
void fn_80111DCC(void);
s32 fn_80120964(void);
s32 fn_80129D10(s32, s32);
s32 fn_8012A2E8(s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_801A936C(void);

/* A state machine on state91: sets up the player and the game flags, waits, moves the camera to the
   player, and in its last state calls fn_800FE8C0 with a flag that says whether valueF2 is above 0. */
void fn_80110140(Controller *e) {
    Player *player = (Player *)&lbl_802C6280;

    fn_800FC5E0(0);
    if (e->state91 > 2) {
        GAME->flagsA80 &= ~0x80000;
        GAME->flagsA80 &= ~0x2000000;
    }
    switch (e->state91) {
    case 0:
        fn_8018A344(1, 3);
        GAME->flagsA8C |= 0x4000000;
        GAME->flagsA74 |= 0x90000000;
        if (player->value1124 >= 1.0f) {
            player->value1124 = 1.0f;
        }
        fn_8009FEC0(8, 4, 6);
        GAME->flagsA8C |= 0x8000000;
        fn_80120964();
        fn_801A936C();
        fn_80129D10(0, 0xC2);
        if (GAME->flagsA70 & 2) {
            if (GAME->valueF2 > 0) {
                fn_800FE8C0(e, 2, 0);
            } else {
                fn_800FE8C0(e, 2, 1);
            }
            fn_800E348C(player, 0, 0, 1, 0);
        } else {
            player->flags2C4 |= 0x40000;
            GAME->player0->flags2C4 |= 0x40000;
            fn_800E348C(player, 0x45, 0, 0, 0);
            player->value7EC = 0.0f;
            e->state91++;
            GAME->flagsA98 |= 0x8100000;
        }
        GAME->valueE4 = 5;
        GAME->flagsA80 |= 0x7000048;
        GAME->flagsA80 &= ~0x38000000;
        fn_800E36CC(player);
        fn_800FE8C0(player, 6, 0);
        fn_800054D8();
        fn_8012A2E8(0, 0x578, 0);
        GAME->flagsA88 |= 0x100000;
        fn_80111DCC();
        GAME->flagsA80 |= 0x40;
        break;
    case 1:
        GAME->flagsA88 |= 0x100000;
        if (!(GAME->flagsA9C & 0x100000)) {
            e->timer9E = 20;
            e->state91++;
        }
        break;
    case 2:
        if (--e->timer9E < 0) {
            GAME->flagsA98 |= 0x100000;
            GAME->flagsA98 &= ~0x8000000;
            GAME->flagsA80 &= ~0x3000000;
            e->state91++;
        }
        break;
    case 3:
        e->handle198 = fn_800E28FC(0x4000000, 0, 0xFF, 40, 0);
        GAME->value52478 = 0.5f;
        e->timer9C = 5;
        e->state91++;
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        GAME->value1B10 -= 0.017453292f;
        GAME->cameraTarget1AF4 = player->position60;
        GAME->cameraPos1B00 = player->position60;
        GAME->cameraPos1B00.y += 200.0f;
        GAME->value1B24 -= 4.0f;
        if (fn_800E2A20(e->handle198) != 0) {
            fn_800E2A5C(e->handle198);
            GAME->flagsA80 |= 0x8000;
            GAME->flagsA80 |= 0x200000;
            GAME->flagsA74 &= ~0x80000000;
            player->flags2C4 &= ~0x40000;
            GAME->player0->flags2C4 &= ~0x40000;
            e->step1A0 = 1;
        }
        if (e->step1A0 != 0) {
            if (--e->timer9C < 0) {
                GAME->flagsA98 |= 0x80200000;
                e->step1A0 = 2;
            }
        }
        if (fn_80110EFC(player) != 0 && e->step1A0 == 2) {
            fn_800FE8C0(player, 6, 0);
            fn_800E348C(player, 0x3A, 0, 1, 5);
            GAME->value52478 = 1.0f;
            e->timer9C = 100;
            GAME->flagsA80 |= 0x1000000;
            e->state91++;
        }
        break;
    case 5:
        if (--e->timer9C < 0) {
            GAME->flagsA74 &= ~0x80000000;
            e->state91++;
        }
        break;
    case 6:
        if (GAME->valueF2 > 0) {
            fn_800FE8C0(e, 2, 0);
        } else {
            fn_800FE8C0(e, 2, 1);
        }
        break;
    }
}
