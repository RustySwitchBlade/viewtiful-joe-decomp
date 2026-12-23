#include "game.h"
#include "game_entity.h"

/* The 0x208-byte controller fn_80111EE0 passes in. */
typedef struct Controller {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 handle9C; /* what fn_800E28FC returned, passed on to fn_800E2A5C */
    s16 timer9E;
    s16 timerA0;
    u8 padA2[0x208 - 0xA2];
} Controller;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x2C4 - 0x90];
    u32 flags2C4;
    u8 pad2C8[0x774 - 0x2C8];
    GameWorldObject *object774;
    u8 pad778[0x7A8 - 0x778];
    u32 flags7A8;
} Player;

/* The words of Game this function touches, by offset; game.h names only some of them. */
typedef struct GameWork {
    Player *player0;
    u8 pad4[0x114 - 0x4];
    u32 flags114;
    u8 pad118[0xA70 - 0x118];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xA80 - 0xA78];
    u32 flagsA80;
    u8 padA84[0xC8C - 0xA84];
    u8 modeC8C;
    u8 modeC8D;
} GameWork;

#define WORK ((GameWork *)lbl_803381B0)

void *memset();
void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A5C(s32);
s32 fn_800FE1AC(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_801121DC(Controller *);
void fn_80112794(void);
void fn_801128E0(void);
s32 fn_80129D10(s32, s32);

/* Runs the controller's current state (state91). State 5, the last, clears the controller; state 2 skips to it when the
   two mode bytes are 2 and 0. */
void fn_80111F18(Controller *controller)
{
    Player *player = (Player *)&lbl_802C6280;

    switch (controller->state91) {
    case 0:
        WORK->flagsA70 |= 0x08000000;
        WORK->flagsA80 |= 0xC000;
        WORK->flagsA80 &= ~0x00300000;
        WORK->flagsA80 |= 0x030C0000;
        fn_80112794();
        if (player->object774 != NULL) {
            player->object774->flagsD0 |= 0x1000;
        }
        controller->timerA0 = 5;
        if (WORK->modeC8C == 0 && WORK->modeC8D == 0 && !(WORK->flags114 & 0x04000000)) {
            fn_800FE1AC(player, 0);
        }
        controller->state91++;
        /* fall through */
    case 1:
        fn_80003480();
        fn_800050EC(0, 2, 0);
        if (--controller->timerA0 < 0) {
            fn_80005108(0, 1);
            controller->state91++;
        }
        break;
    case 2:
        WORK->flagsA80 |= 0x18000000;
        WORK->flagsA80 &= ~0x0003C000;
        controller->handle9C = fn_800E28FC(0x04000000, 0xFF, 0x80, 60, 0);
        fn_80129D10(0, 0xC0);
        fn_801128E0();
        player->flags2C4 &= ~0x00040000;
        WORK->player0->flags2C4 &= ~0x00040000;
        controller->timer9E = 120;
        player->flags7A8 &= ~1;
        player->flags8C &= ~0x2000;
        if (WORK->modeC8C == 2 && WORK->modeC8D == 0) {
            controller->state91 = 5;
        } else {
            controller->state91++;
        }
        break;
    case 3:
        if (--controller->timer9E < 0) {
            controller->timer9E = 0;
            if (fn_801121DC(controller) != 0) {
                controller->state91++;
            }
        }
        break;
    case 4:
        controller->timer9E = 0;
        controller->state91++;
        break;
    case 5:
        WORK->flagsA80 &= ~0x5B0C0000;
        WORK->flagsA70 &= ~0x08000000;
        player->flags7A8 |= 1;
        player->flags8C |= 0x2000;
        if (WORK->modeC8C == 2 && WORK->modeC8D == 0) {
            fn_800FE8C0(player, 1, 0x17);
        }
        WORK->flagsA70 &= ~0xC000;
        WORK->flagsA74 |= 0x01000000;
        fn_800E2A5C(controller->handle9C);
        fn_800E28FC(0x14000000, 0x80, 0, 30, 0);
        memset(controller, 0, 0x208);
        break;
    }
}
