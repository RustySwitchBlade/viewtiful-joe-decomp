#include "game.h"

typedef struct Block40 {
    u32 words[16];
} Block40;

typedef struct SaveData {
    u8 pad0[0x18];
    u16 valueE0;
    u16 valueE2;
    u8 pad1C[0x20];
    Block40 options;
    u8 data7C[0x13];
    u8 visits;
    u8 data90[4];
    u8 data94[0x318];
} SaveData;

typedef struct RestoreWork {
    u8 pad0[0xE0];
    u16 valueE0;
    u16 valueE2;
    u16 valueE4;
    u16 valueE6;
    u8 padE8[9];
    u8 difficulty;
    u16 continues;
    u8 padF4[0x104 - 0xF4];
    Block40 options;
    u32 value144;
    u32 value148;
    u8 data14C[0xC];
    u8 stage158;
    u8 area159;
    u16 value15A;
    u8 pad15C;
    u8 mode15D;
    u8 pad15E;
    s8 visits;
    u8 data160[4];
    u8 pad164[0x57C - 0x164];
    s8 entry;
    u8 pad57D[0xA64 - 0x57D];
    u32 valueA64;
    u32 valueA68;
    u32 valueA6C;
} RestoreWork;

typedef struct Player {
    u8 pad0[0x112A];
    s16 vfxReserve;
} Player;

#define WORK ((RestoreWork *)lbl_803381B0)

extern SaveData lbl_802D8C20;
extern SaveData lbl_802D8FD0;
void fn_800E0E2C(void);
void memcpy();

void fn_8011A468(void)
{
    SaveData *save = &lbl_802D8FD0;
    RestoreWork *game;
    s32 isMode4;
    u32 *flags;
    Player *player;

    isMode4 = WORK->mode15D == 4;
    WORK->valueE2 = save->valueE2;
    WORK->valueE0 = save->valueE0;
    memcpy(WORK->data14C, save->data7C, 0x18);
    memcpy((u8 *)lbl_803381B0 + 0x730, save->data94, 0x318);
    WORK->options = save->options;
    game = WORK;
    game->entry = -1;
    game->value144 = 0;
    game->value148 = 0;
    if (WORK->difficulty == 0) {
        WORK->continues = 4;
    } else {
        WORK->continues = 2;
    }
    WORK->valueE4 = WORK->valueE6;
    WORK->valueA64 = 0;
    WORK->valueA68 = 0;
    WORK->valueA6C = 0;
    player = (Player *)&lbl_802C6280;
    player->vfxReserve = 0;
    if (WORK->visits <= 99) {
        WORK->visits++;
    }
    save = &lbl_802D8C20;
    save->visits = WORK->visits;
    save = &lbl_802D8FD0;
    save->visits = WORK->visits;
    if (WORK->value15A != 0) {
        if (isMode4) {
            fn_800E0E2C();
        }
        WORK->stage158 = 8;
        WORK->area159 = 0;
        flags = &lbl_803381B4;
        *flags |= 0x100000;
    }
}
