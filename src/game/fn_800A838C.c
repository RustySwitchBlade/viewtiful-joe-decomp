#include "game.h"

void fn_800DD9A0(void *, void *);
extern void (*lbl_8021DE8C[])(void *);
extern void (*lbl_8021DEA4[])(void *);
extern void (*lbl_8021DEB8[])(void *);
extern u8 lbl_8021E008[], lbl_8021E040[], lbl_8021E078[];

void fn_800A838C(void *arg0) {
    u8 *e = (u8 *)arg0;
    f32 dt = lbl_803381B0->value52484;
    u8 state = e[0x91];

    *(f32 *)(e + 0xa4) += dt;
    *(f32 *)(e + 0xa8) += dt;
    if (state == 0) {
        lbl_8021DE8C[e[0x92]](arg0);
    } else if (state == 1 || state == 8) {
        lbl_8021DEA4[e[0x92]](arg0);
    } else {
        lbl_8021DEB8[e[0x92]](arg0);
    }
    if (!(*(u32 *)(e + 0x7a8) & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021E008);
        fn_800DD9A0(arg0, lbl_8021E040);
        fn_800DD9A0(arg0, lbl_8021E078);
    }
}
