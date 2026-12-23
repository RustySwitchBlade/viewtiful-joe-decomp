#include "game.h"

typedef struct Stream {
    u16 active;
    u8 pad2[7];
    s8 state9;
    u8 padA[0x142];
} Stream;

extern Stream lbl_802EACE4[4];
extern char *lbl_8023BFE8[];
extern u8 lbl_80337848[8];

void fn_800C2610();

/* Prints one line for each of the four streams: its number and the name of its state. */
void fn_801282E4(void *menu, s32 x, s32 y) {
    s32 i;

    x += 0xA8;
    for (i = 0; i < 4; i++) {
        if (lbl_802EACE4[i].active == 0) {
            fn_800C2610(x, y, 7, 1, "%02d : NO MOVE\n", i);
        } else {
            fn_800C2610(x, y, lbl_80337848[lbl_802EACE4[i].state9], 1, "%02d : %s\n", i,
                        lbl_8023BFE8[lbl_802EACE4[i].state9]);
        }
        y += 14;
    }
}
