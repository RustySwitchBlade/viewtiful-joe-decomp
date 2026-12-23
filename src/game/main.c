#include "game.h"
#include "dolphin_vi.h"

void fn_800E1758(void);
void fn_800E4D38(void);
void StartupState(void);
void fn_800E32FC(int, void (*)(void));
void fn_800E2074(void);
void fn_800F8D7C(void);
int MoviePlaybackLoop(void);
void fn_800E31E4(void);
void fn_80122800(void);
void fn_800E2230(void);
int fn_8000B650(void);
void fn_800E22A8(void);
void fn_800E1B1C(void);
void fn_800E1D5C(void);

/* GCC inserts the call to __main (global constructors) at the top of main. */
void main(void) {
    fn_800E1758();
    fn_800E4D38();

restart:
    fn_800E32FC(0, StartupState);

    for (;;) {
        fn_800E2074();
        fn_800F8D7C();
        if (MoviePlaybackLoop() != 0) {
            fn_800E31E4();
            fn_80122800();
            fn_800E2230();
            if (fn_8000B650() != 0) {
                fn_800E22A8();
                fn_800E1B1C();
            }
        }

        if ((lbl_803381B4 & 0x28000000) == 0x08000000) {
            fn_800E1D5C();
            goto restart;
        }

        /* Wait for the next vertical retrace */
        while (VIGetRetraceCount() < lbl_803381B0->lastRetrace + 1) {
            VIWaitForRetrace();
        }
        lbl_803381B0->lastRetrace = VIGetRetraceCount();
        lbl_803381B0->frameCount++;
    }
}
