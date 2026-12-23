#include "game.h"

extern u8 lbl_802DDEB4[];
typedef struct Menu {
    u8 pad0;
    s8 index;
    s8 state;
    u8 pad3[2];
    u8 flag5;
    u8 flag6;
    u8 pad7[0xD];
    s16 ids[6];
    s16 entryIndex;
} Menu;
extern Menu lbl_8030B220;

void fn_80127278(void *, void *);
void fn_8012733C(void *, void *, s32, s32);
void fn_80127874(void *, void *, s32, s32);
void fn_80128218(void *, s32, s32);
void fn_801283A4(void);
void fn_80128944(void *, void *, void *);

void fn_80127150(void) {
    Menu *global = &lbl_8030B220;
    s16 id = global->ids[global->index];
    u8 *record = lbl_802DDEB4 + id * 0x20;
    u8 *entry = *(u8 **)(record + 4);
    s8 state;
    entry += global->entryIndex * 0x18;
    state = global->state;

    switch (state) {
    case 0:
        fn_80127278(global, entry);
        break;
    case 1:
    case 2:
        fn_80127278(global, entry);
        if (global->flag5 == 0) {
            fn_8012733C(record, entry, 0xB8, 0x54);
            fn_80128218(global, 0x18, 0x54);
            break;
        }
        fn_80128944(global, record, entry);
        break;
    case 3:
        if (global->flag6 == 0) {
            fn_80127278(global, entry);
            fn_80127874(record, entry, 0xB8, 0x54);
            fn_80128218(global, 0x18, 0x54);
        } else {
            fn_801283A4();
        }
        break;
    }

}
