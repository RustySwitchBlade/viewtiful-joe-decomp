#include "game.h"

void fn_800C2610();
void fn_80128F6C();
extern u8 lbl_80205D48[];
extern u8 lbl_80205D54[];
extern u8 lbl_80205D64[];
extern u8 lbl_80205D74[];
extern u8 lbl_80205D84[];
extern u8 lbl_80205D98[];
extern u8 lbl_80205DAC[];
extern u8 lbl_80205DC0[];
extern u8 lbl_80205DD4[];
extern u8 lbl_802DBFB4[];

void fn_80128DEC(void *arg0) {
    void *var_r30;

    fn_80128F6C();
    var_r30 = (*(s32 *)((u8 *)arg0 + 0x754));
    if (var_r30 == NULL) {
        var_r30 = lbl_802DBFB4;
    }
    fn_800C2610(0x178, 0x54, 0, 1, lbl_80205D48);
    fn_800C2610(0x178, 0x62, 0, 1, lbl_80205D54, (*(s16 *)((u8 *)var_r30 + 0x6E)));
    fn_800C2610(0x178, 0x70, 0, 1, lbl_80205D64, (*(s32 *)((u8 *)var_r30 + 0x60)));
    fn_800C2610(0x178, 0x7E, 0, 1, lbl_80205D74, (*(s32 *)((u8 *)var_r30 + 0x64)));
    fn_800C2610(0x178, 0x8C, 0, 1, lbl_80205D84, (*(s16 *)((u8 *)var_r30 + 0x68)));
    fn_800C2610(0x178, 0x9A, 0, 1, lbl_80205D98, (*(s16 *)((u8 *)var_r30 + 0x6A)));
    fn_800C2610(0x178, 0xA8, 0, 1, lbl_80205DAC, (*(s16 *)((u8 *)var_r30 + 0x6C)));
    fn_800C2610(0x178, 0xB6, 0, 1, lbl_80205DC0, (*(s16 *)((u8 *)var_r30 + 0x58)));
    fn_800C2610(0x178, 0xC4, 0, 1, lbl_80205DD4, (*(s16 *)((u8 *)var_r30 + 0x5A)));
}
