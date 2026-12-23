#include "game.h"

void fn_801A82D0(void);
void fn_800C3370(void);
void fn_801A430C(void);
void fn_801A44C0(void);
void fn_801A45EC(void);
void fn_800D32AC(void);
void fn_800D3580(void);

void fn_800E2230(void) {
    fn_801A82D0();
    if (!(lbl_803381B0->flagsA80 & 0x4000)) {
        fn_800C3370();
    }
    if (!(lbl_803381B0->flagsA70 & 0x200000)) {
        fn_801A430C();
        fn_801A44C0();
        fn_801A45EC();
    }
    fn_800D32AC();
    fn_800D3580();
}
