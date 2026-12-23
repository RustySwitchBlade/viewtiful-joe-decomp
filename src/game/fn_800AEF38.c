#include "game.h"
void fn_800A42C4(void *, s32, s32, s32, s32);
void fn_800B33B8(void *);
s32 fn_800E36CC(void *);
void fn_800FE8C0(void *, s32, s32);
void fn_80129D10(s32, s32);
void fn_800AEF38(void *e) {
    u8 state = *(u8 *)((u8 *)e + 0x92);
    switch (state) {
    case 0:
        fn_800A42C4(e, 0x47, 0, 0, 0);
        fn_800B33B8(e);
        fn_80129D10(0, 0x40);
        *(u8 *)((u8 *)e + 0x92) = *(u8 *)((u8 *)e + 0x92) + 1;
    case 1:
        if (fn_800E36CC(e)) fn_800FE8C0(e, 1, 0x19);
        return;
    }
}
