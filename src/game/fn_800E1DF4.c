#include "game.h"
#include "game_video.h"
#include "dolphin_vi.h"

u32 VIGetTvFormat(void);
void OSPanic(const char* file, int line, const char* format, ...);
void VIConfigure(GameRenderMode* mode);
void* GXInit(void* buffer, u32 size);
void GXSetViewport(f32 x, f32 y, f32 w, f32 h, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
void GXSetDispCopySrc(u16 x, u16 y, u16 w, u16 h);
void GXSetDispCopyDst(u16 w, u16 h);
u32 GXSetDispCopyYScale(f32 scale);
void GXSetCopyFilter(u8 aa, u8 samples[12][2], u8 filter, u8 coefficients[7]);
void GXSetPixelFmt(int format, int depthFormat);
void GXCopyDisp(void* buffer, u8 clear);
void GXSetDispCopyGamma(int gamma);
void VISetNextFrameBuffer(void* buffer);
void VIFlush(void);
void VISetBlack(int black);
void GXSetCopyClear(u32* color, u32 depth);
extern void* lbl_803381C4;
extern void* lbl_803381C8;

void fn_800E1DF4(void) {
    u32 color;
    int format;
    void* secondBuffer;
    GameRenderMode* mode = &lbl_80223360;
    lbl_803381B0->viewportY = lbl_803381B0->viewportX = 0;
    lbl_803381B0->viewportWidth = mode->fbWidth;
    lbl_803381B0->viewportHeight = mode->efbHeight;
    format = VIGetTvFormat();
    if (format != 0) {
        if (format == 2) {
            mode->tvMode = 8;
        } else {
            OSPanic("D:/NGC/redhot/prog/main_sub.c", 0xBC, "invalid TV format\n");
        }
    }
    secondBuffer = (void*)(0x80400000 +
        (((u16)mode->fbWidth + 15) & 0xFFF0) * mode->xfbHeight * 2);
    lbl_803381B0->frameBuffer0 = (void*)0x80400000;
    lbl_803381B0->nextFrameBuffer = lbl_803381B0->frameBuffer1 = secondBuffer;
    VIConfigure(mode);
    lbl_803381C4 = (void*)0x80508000;
    lbl_803381C8 = GXInit((void*)0x80508000, 0x40000);
    GXSetViewport(0, 0, (u16)mode->fbWidth, mode->xfbHeight, 0, 100000.0f);
    GXSetScissor(0, 0, (u16)mode->fbWidth, mode->xfbHeight);
    GXSetDispCopySrc(0, 0, (u16)mode->fbWidth, mode->xfbHeight);
    GXSetDispCopyDst((u16)mode->fbWidth, mode->xfbHeight);
    GXSetDispCopyYScale((f32)mode->xfbHeight / (f32)(u16)mode->efbHeight);
    GXSetCopyFilter(mode->antialiasing, mode->samplePattern, 1, mode->verticalFilter);
    if (mode->antialiasing) {
        GXSetPixelFmt(2, 0);
    } else {
        GXSetPixelFmt(0, 0);
    }
    GXCopyDisp(lbl_803381B0->nextFrameBuffer, 0);
    GXSetDispCopyGamma(0);
    VISetNextFrameBuffer(lbl_803381B0->frameBuffer0);
    lbl_803381B0->nextFrameBuffer = lbl_803381B0->frameBuffer1;
    VIFlush();
    VIWaitForRetrace();
    VISetBlack(0);
    lbl_803381B0->clearColor.rgba[0] = 0;
    lbl_803381B0->clearColor.rgba[1] = 0;
    lbl_803381B0->clearColor.rgba[2] = 0;
    lbl_803381B0->clearColor.rgba[3] = 0;
    color = lbl_803381B0->clearColor.word;
    GXSetCopyClear(&color, 0xFFFFFF);
    GXCopyDisp(lbl_803381B0->nextFrameBuffer, 1);
}
