#include "game.h"

void OSReport();
void fn_8012024C(s32, s32);
void AXRegisterAuxACallback(s32, s32);
void AXRegisterAuxBCallback(s32, s32);
extern u8 lbl_80205244[];
extern u8 lbl_80205258[];
extern u8 lbl_8023B804[];
extern s32 lbl_80337830[2];

void fn_8011FED4(void *arg0) {
    if ((*(u16 *)((u8 *)arg0 + 0x0)) & 3) {
        if ((s16) (*(s16 *)((u8 *)arg0 + 0x2)) == 0) {
            AXRegisterAuxACallback(0, 0);
        } else {
            AXRegisterAuxBCallback(0, 0);
        }
        if ((*(u16 *)((u8 *)arg0 + 0x0)) & 1) {
            fn_8012024C(arg0, (*(s16 *)((u8 *)arg0 + 0x4)));
        }
    }
    (*(u16 *)((u8 *)arg0 + 0x0)) = 0U;
    (*(s16 *)((u8 *)arg0 + 0x4)) = 0;
    OSReport(lbl_80205244, lbl_80337830[*(s16 *)((u8 *)arg0 + 0x2)]);
    OSReport(lbl_80205258, *(s32 *)((u8 *)lbl_8023B804 + ((*(s16 *)((u8 *)arg0 + 0x4)) * 4)));
}
