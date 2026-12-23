#include "game.h"

void fn_8009FEC0(s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);

void fn_8014AE5C(void *arg0) {
    register u8 temp_r10 asm("r10");

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r10) {
    case 0:
        if ((s32) (lbl_803381B0->flagsA90 & 0x30000000) == 0x30000000) {
            { register u8 next asm("r0"); next = temp_r10 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
            return;
        }
        return;
    case 1:
        fn_8018A344(1, 3);
        fn_8009FEC0(0x30, 3, 6);
        fn_8009FEC0(0x31, 3, 6);
        fn_8009FEC0(0x9C, 3, 6);
        fn_8009FEC0(0x9D, 3, 6);
        fn_8009FEC0(0x1C, 4, 6);
        (*(s32 *)((u8 *)arg0 + 0x1C0)) = fn_80129D10(1, 0x24);
        fn_800FE8C0(arg0, 1, 0);
        break;
    }
}
