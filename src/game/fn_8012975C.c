#include "game.h"

extern s8 lbl_8030B220[];
extern s16 lbl_802D95C0[];
extern char lbl_80205EB4[];
extern char lbl_80205EB8[];
extern char lbl_80206380[];
extern char lbl_80206398[];
extern char lbl_802063B0[];
extern char lbl_802063C8[];
extern char lbl_802063E0[];
extern char lbl_802063F8[];
void fn_800C2610();

void fn_8012975C(void)
{
    s8 *menu = lbl_8030B220;
    s16 *work = lbl_802D95C0;

    fn_800C2610(0xA8, menu[0x35] * 14 + 0x54, 4, 1, lbl_80205EB4);
    fn_800C2610(0x160, menu[0x35] * 14 + 0x54, 4, 1, lbl_80205EB8);
    fn_800C2610(0xB8, 0x54, 0, 1, lbl_80206380, work[0x17] >> 8);
    fn_800C2610(0xB8, 0x62, 0, 1, lbl_80206398, work[0x18] >> 8);
    fn_800C2610(0xB8, 0x70, 0, 1, lbl_802063B0, work[0x19] >> 8);
    fn_800C2610(0xB8, 0x7E, 0, 1, lbl_802063C8, work[0x1A] >> 8);
    fn_800C2610(0xB8, 0x8C, 0, 1, lbl_802063E0, work[0x1B] >> 8);
    fn_800C2610(0xB8, 0x9A, 0, 1, lbl_802063F8, work[0x1C] >> 8);
}
