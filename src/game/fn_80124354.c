#include "game.h"

typedef struct Obj14C {
    u16 active;
    u8 pad2[7];
    s8 kind;
    u8 padA[0x14C - 0xA];
} Obj14C;

typedef struct Ctl {
    u8 pad0[0x14];
    s32 value14;
    u8 pad18[8];
    u16 flags20;
} Ctl;

void fn_8012468C(Obj14C *);
void fn_80125BD4(Obj14C *);
void fn_80125D74(Obj14C *);
extern void (*lbl_8023B854[])(Obj14C *);
extern Ctl lbl_802D95C0;
extern Obj14C lbl_802EACE4[4];

void fn_80124354(void) {
    u32 i;

    if (lbl_802D95C0.value14 != -1) {
        lbl_802D95C0.value14 = 0;
    }
    if (lbl_802D95C0.flags20 & 1) {
        lbl_802D95C0.flags20 |= 0x20;
    }
    i = 0;
    do {
        if (lbl_802EACE4[i].active != 0) {
            fn_80125BD4(&lbl_802EACE4[i]);
            fn_8012468C(&lbl_802EACE4[i]);
            lbl_8023B854[lbl_802EACE4[i].kind](&lbl_802EACE4[i]);
            fn_80125D74(&lbl_802EACE4[i]);
        }
        i++;
    } while (i < 4);
}
