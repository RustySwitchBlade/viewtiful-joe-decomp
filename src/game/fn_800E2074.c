#include "game.h"

extern u8 lbl_80223378[];
u32 VIGetNextField(void);
void GXSetViewportJitter(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ, u32 field);
void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void GXSetColorUpdate(u8 enable);
void GXSetAlphaUpdate(u8 enable);

void fn_800E2074(void) {
    if (lbl_80223378[0]) {
        GXSetViewportJitter(lbl_803381B0->viewportX, lbl_803381B0->viewportY,
            lbl_803381B0->viewportWidth, lbl_803381B0->viewportHeight,
            0.0f, 1.0f, VIGetNextField());
    } else {
        GXSetViewport(lbl_803381B0->viewportX, lbl_803381B0->viewportY,
            lbl_803381B0->viewportWidth, lbl_803381B0->viewportHeight, 0.0f, 1.0f);
    }
    GXSetScissor(lbl_803381B0->viewportX, lbl_803381B0->viewportY,
        lbl_803381B0->viewportWidth, lbl_803381B0->viewportHeight);
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
}
