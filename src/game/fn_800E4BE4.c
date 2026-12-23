#include "game.h"
#include "dolphin_vi.h"

int MovieIsActive(void);
void fn_800E2074(void);
void fn_800F8D7C(void);
void fn_800E4E14(void);
void fn_800E4C88(void);
void fn_800E1B1C(void);
int fn_8000B650(void);

/* Service the alternate frame loop, waiting one or two retraces per pass. */
int MoviePlaybackLoop(void) {
    u32 previous;
    u32* flags;
    while (MovieIsActive() != 0) {
        fn_800E2074();
        fn_800F8D7C();
        fn_800E4E14();
        fn_800E4C88();
        fn_800E1B1C();
        if (fn_8000B650() == 0) {
            return 0;
        }
        flags = &lbl_803381B4;
        goto check_retrace;
wait_retrace:
        VIWaitForRetrace();
check_retrace:
        {
            previous = lbl_803381B0->lastRetrace;
            if (VIGetRetraceCount() < ((*flags & 0x1000) ? previous + 1 : previous + 2)) {
                goto wait_retrace;
            }
        }
        lbl_803381B0->lastRetrace = VIGetRetraceCount();
    }
    return 1;
}
