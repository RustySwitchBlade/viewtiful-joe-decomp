#include "game.h"

void fn_800C2610();
extern u8 lbl_802058A8[];
extern u8 lbl_802058B4[];
extern u8 lbl_802058C0[];
extern u8 lbl_802058CC[];

void fn_80127B5C(void *arg0) {
    fn_800C2610(0xD0, 0x16C, 0, 1, lbl_802058A8, (*(s16 *)((u8 *)arg0 + 0x14)));
    fn_800C2610(0xD0, 0x17A, 0, 1, lbl_802058B4, (*(s16 *)((u8 *)arg0 + 0x16)));
    fn_800C2610(0xD0, 0x196, 0, 1, lbl_802058C0, (*(s16 *)((u8 *)arg0 + 0x22)));
    fn_800C2610(0xD0, 0x1A4, 0, 1, lbl_802058CC, (*(s16 *)((u8 *)arg0 + 0x20)));
}
