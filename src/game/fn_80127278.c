#include "game.h"

extern u8 lbl_8030B220[];
extern u8 lbl_8023BFD8[];
extern u8 lbl_802055D4[];
extern u8 lbl_802055E8[];
extern u8 lbl_802055FC[];
void fn_800C2610();

void fn_80127278(void *global, void *entry) {
    fn_800C2610(0x18, 0x54, 0, 1, *(u32 **)(lbl_8023BFD8 + (s8)*((u8 *)global + 2) * 4));
    fn_800C2610(0x18, 0x70, 0, 1, lbl_802055D4, *(u16 *)entry);
    fn_800C2610(0x18, 0x7E, 0, 1, lbl_802055E8, *(u16 *)((u8 *)entry + 0x16));
    fn_800C2610(0x18, 0x8C, 0, 1, lbl_802055FC, *(u16 *)((u8 *)entry + 0xE));
}
