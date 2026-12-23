#include "game.h"
#include "dolphin_vi.h"

void fn_800E1C04(void);
int DVDCheckDisk(void);
void GXAbortFrame(void);
void GXDrawDone(void);
int PADRecalibrate(u32 mask);
void OSResetSystem(int reset, u32 code, int forceMenu);
void VISetBlack(int black);
void VIFlush(void);

void fn_800E1D5C(void) {
    if (!(lbl_803381B4 & 0x200) ||
        (DVDCheckDisk() == 1 && !(lbl_803381B4 & 0x02000000))) {
        fn_800E1C04();
        return;
    }
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    GXAbortFrame();
    GXDrawDone();
    PADRecalibrate(0xF0000000);
    if (lbl_803381B4 & 0x02000000) {
        OSResetSystem(1, 0, 1);
    } else {
        OSResetSystem(1, 0, 0);
    }
}
