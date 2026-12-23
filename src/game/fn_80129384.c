#include "game.h"
void fn_800C2610();
extern char lbl_802060E0[];
extern char lbl_80206108[];
extern char lbl_80206130[];
extern char lbl_80206158[];
extern char lbl_802061A8[];
void fn_80129384(void *a, u8 *s, void *b, int y) {
    fn_800C2610(b, y, 0, 1, lbl_802060E0, *(f32 *)(s + 0x33C));
    fn_800C2610(b, y + 0xE, 0, 1, lbl_80206108, *(f32 *)(s + 0x334));
    fn_800C2610(b, y + 0x1C, 0, 1, lbl_80206130, *(f32 *)(s + 0x32C));
    fn_800C2610(b, y + 0x2A, 0, 1, lbl_80206158, *(f32 *)(s + 0x338));
    fn_800C2610(b, y + 0x38, 0, 1, lbl_802061A8, *(f32 *)(s + 0x330));
}
