#include "game.h"

typedef struct Aux {
    u8 pad0[8];
    u32 memorySize;
    u8 padC[0x69C];
} Aux;

typedef struct Menu {
    u8 pad0;
    u8 value1;
    u8 pad2;
    s8 bus;
    u8 pad4[4];
    s32 flags;
    u8 padC[0x22];
    s16 effect;
    s8 status[4];
    s8 cursor;
    u8 pad35[0x1A];
    s8 auxA;
    s8 auxB;
    u8 pad51[0x17];
    s8 streamAuxA;
    s8 streamAuxB;
} Menu;

typedef void (*PrintEffect)(Menu *, Aux *, s32, s32);

extern Menu lbl_8030B220;
extern Aux lbl_802D9664[];
extern char *lbl_80337860[2]; /* "AUX A", "AUX B" */
extern char *lbl_8023C030[6];
extern PrintEffect lbl_8023C048[6];
extern char lbl_80205EB4[];
extern char lbl_80205EB8[];
void fn_800C2610();

/* Prints the effect of one of the two auxiliary buses (AUX A, AUX B): its name, its status and its parameters. */
void fn_80128FBC(void) {
    Menu *menu = &lbl_8030B220;
    Aux *aux = &lbl_802D9664[menu->bus];

    fn_800C2610(0x18, 0x54, 0, 1, lbl_80337860[menu->bus]);
    fn_800C2610(0x18, 0x70, menu->status[menu->bus] > 0 ? 4 : 0, 1, lbl_8023C030[menu->effect]);
    if (menu->effect != 0) {
        switch (menu->status[menu->bus]) {
        case 1:
            fn_800C2610(0x18, 0x8C, 4, 1, "EXECUTED.");
            fn_800C2610(0x18, 0x10A, 0, 1, "USE MEMORY is %7d (0x%06XH) Bytes.", aux->memorySize, aux->memorySize);
            break;
        case 0:
            if (menu->flags & 0x10) fn_800C2610(0x18, 0x8C, 0, 1, "CHANGING.");
            break;
        case -1:
            fn_800C2610(0x18, 0x8C, 7, 1, "STOPPED.");
            break;
        }
        fn_800C2610(0x80, menu->cursor * 14 + 0x54, 4, 1, lbl_80205EB4);
        fn_800C2610(0x1D8, menu->cursor * 14 + 0x54, 4, 1, lbl_80205EB8);
        lbl_8023C048[menu->effect](menu, aux, 0x90, 0x54);
        if (menu->value1 == 0) {
            fn_800C2610(0x90, 0xE0, 0, 1, "I.S.S.(SIT) AUX A : %3d", menu->auxA);
            fn_800C2610(0x90, 0xEE, 0, 1, "I.S.S.(SIT) AUX B : %3d", menu->auxB);
        } else {
            fn_800C2610(0x90, 0xE0, 0, 1, "Stream(RIT) AUX A : %3d", menu->streamAuxA);
            fn_800C2610(0x90, 0xEE, 0, 1, "Stream(RIT) AUX B : %3d", menu->streamAuxB);
        }
    }
}
