#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void fn_8018A344(s32, s32);
extern f32 lbl_80206DC4[];
extern f32 lbl_80206DC8[];
extern f32 lbl_80206DCC[];
extern f32 lbl_80206DD0[];
extern f32 lbl_80206DD4[];
extern f32 lbl_80206DD8[];

void fn_8013638C(void *arg0) {
    fn_8018A344(3, 3);
    lbl_803381B0->flagsA98 |= 0x1000;
    fn_8009FEC0(0x82, 3, 6);
    fn_8009FEC0(0xBA, 4, 6);
    fn_800A0094(0x125, 6);
    lbl_803381B0->flagsA80 |= 0xC0000;
    fn_800050EC(0, 0, 0);
    fn_80004FF8(lbl_80206DC4[0], lbl_80206DC8[0], lbl_80206DCC[0], lbl_80206DD0[0], lbl_80206DD4[0], lbl_80206DD8[0]);
    (*(u16 *)((u8 *)arg0 + 0x9E)) = 0;
}
