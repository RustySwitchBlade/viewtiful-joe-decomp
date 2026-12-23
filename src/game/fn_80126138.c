#include "game.h"

char *strcpy(char *, const char *);

typedef struct Menu {
    u8 pad0;
    s8 index;
    s8 state;
    s8 bus;
    u8 pad4[8];
    s16 valueC;
    s16 valueE;
    s32 value10;
    s16 ids[6];
    s16 entryIndex;
    u8 pad22[0x7A];
    char text9C[0x100];
    char text19C[0x380];
    s32 values51C[32];
    s32 values59C[4];
    u8 pad5AC[0x1AC];
    s32 value758;
    u8 pad75C[0x104];
} Menu;

extern Menu lbl_8030B220;
extern s32 lbl_802D95CC[];

/* Clears the menu's work area and sets its starting values. */
void fn_80126138(void) {
    u8 *p = (u8 *)&lbl_8030B220;
    Menu *menu;
    u32 i;

    for (i = 0; i < sizeof(Menu); i++) {
        *p++ = 0;
    }
    menu = &lbl_8030B220;
    menu->index = 0;
    menu->bus = 0;
    menu->valueC = 1;
    menu->valueE = 7;
    menu->ids[2] = 32;
    menu->ids[3] = 4;
    strcpy(menu->text9C, "/");
    strcpy(menu->text19C, "/");
    for (i = 0; i < 32; i++) {
        menu->values51C[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        menu->values59C[i] = 0;
    }
    menu->value758 = lbl_802D95CC[0];
}
