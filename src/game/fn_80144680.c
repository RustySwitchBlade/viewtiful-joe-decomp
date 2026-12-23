#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u8 pad9E[0x198 - 0x9E];
    s32 handle198;
} Ctl;

s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_8009F65C(s32);
void fn_800050EC(s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);

/* Steps state91: 0 calls fn_800E28FC and keeps its result; 1 waits for fn_800E2A20 to return nonzero, then
   places the player by modeC8C; 2 sets the player's referenceY while timer9C runs down in modes 1 and 4,
   then calls fn_800E28FC again and fn_800FE8C0. */
void fn_80144680(Ctl *e) {
    switch (e->state91) {
    case 0:
        e->handle198 = fn_800E28FC(0x4000000, 0, 0xFF, 10, 0);
        lbl_803381B0->flagsA80 |= 0x08000000;
        e->state91++;
        break;
    case 1:
        if (fn_800E2A20(e->handle198)) {
            fn_8009F65C(1);
            fn_800050EC(0, 2, 0);
            if ((s8)lbl_803381B0->modeC8C == 1) {
                lbl_802C6280.referenceY = lbl_802C6280.position184.y = -3569.0f;
                lbl_802C6280.position184.z = 14663.0f;
            } else if ((s8)lbl_803381B0->modeC8C == 4) {
                lbl_802C6280.referenceY = lbl_802C6280.position184.y = -3569.0f;
                lbl_802C6280.position184.z = 27732.0f;
            }
            e->timer9C = 5;
            lbl_803381B0->flagsA80 &= ~0x08000000;
            e->state91++;
        }
        break;
    case 2:
        if ((s8)lbl_803381B0->modeC8C == 1 || (s8)lbl_803381B0->modeC8C == 4) {
            lbl_802C6280.referenceY = -4069.0f;
        }
        if (--e->timer9C < 0) {
            fn_800E2A5C(e->handle198);
            e->handle198 = fn_800E28FC(0x14000000, 0xFF, 0, 10, 0);
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}
