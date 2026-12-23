#include "game.h"

void GXDrawDone(void);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetColorUpdate(u8 enable);
void GXCopyDisp(void* buffer, u8 clear);
void VISetNextFrameBuffer(void* buffer);
void VIFlush(void);

/* Present the completed frame and select the other display buffer. */
void fn_800E22A8(void) {
    void* buffer;

    GXDrawDone();
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXCopyDisp(lbl_803381B0->nextFrameBuffer, 1);
    GXDrawDone();
    VISetNextFrameBuffer(lbl_803381B0->nextFrameBuffer);
    VIFlush();
    buffer = lbl_803381B0->frameBuffer0;
    if (lbl_803381B0->nextFrameBuffer == buffer) {
        lbl_803381B0->nextFrameBuffer = lbl_803381B0->frameBuffer1;
    } else {
        lbl_803381B0->nextFrameBuffer = buffer;
    }
}
