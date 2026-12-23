#include "game.h"

int fn_800E5104(void* buffer);
void VISetNextFrameBuffer(void* buffer);
void VIFlush(void);

void fn_800E4C88(void) {
    void* buffer;
    if (fn_800E5104(lbl_803381B0->nextFrameBuffer) == 0) {
        VISetNextFrameBuffer(lbl_803381B0->nextFrameBuffer);
        VIFlush();
        buffer = lbl_803381B0->frameBuffer0;
        if (lbl_803381B0->nextFrameBuffer == buffer) {
            lbl_803381B0->nextFrameBuffer = lbl_803381B0->frameBuffer1;
        } else {
            lbl_803381B0->nextFrameBuffer = buffer;
        }
    }
}
