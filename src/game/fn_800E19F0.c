#include "game.h"
#include "dolphin_vi.h"

typedef void (*StateFunc)(void);

void fn_800E0C1C(void);
void fn_8000BF14(void);
void fn_800C3194(void);
void fn_80129B5C(void);
void fn_800E3380(StateFunc next);
void fn_800D868C(void);
void TitleState(void);

/* Startup state registered by main(); resets timing, runs setup, then picks the next state. */
void StartupState(void) {
    u32 retrace = VIGetRetraceCount();
    Game* g = lbl_803381B0;
    g->unkC0 = 1;
    g->unkC2 = 0xD37;
    g->lastRetrace = retrace;
    lbl_803381B0->unk580 = (void*)0x808D0000;
    lbl_803381B0->unk584 = 0;
    fn_800E0C1C();
    fn_8000BF14();
    fn_800C3194();
    fn_80129B5C();
    if (lbl_803381B0->flags574 & 0x40000) {
        fn_800E3380(fn_800D868C);
    } else {
        fn_800E3380(TitleState);
    }
}
