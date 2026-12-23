#include "game.h"

void fn_800050EC(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018B2E8(s32, s32);

void fn_80156D94(void *arg0) {
    lbl_802C6280.position184.y = 14000.0f;
    lbl_802C6280.position184.z = 2100.0f;
    (*(f32 *)(((u8 *)&lbl_802C6280) + 0x194)) = (f32) 0.0f;
    lbl_802C6280.referenceY = 0.0f;
    lbl_802C6280.value7EC = -20.0f;
    fn_800050EC(0, 2, 0);
    fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
    fn_8012A478();
    if (fn_8012A4B0() != 0) {
        fn_8012A368(0x19);
        fn_8018B2E8(0x425, 0x157);
        lbl_803381B0->flagsA90 |= 0x40;
        (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    }
}
