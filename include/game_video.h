#ifndef GAME_VIDEO_H
#define GAME_VIDEO_H
#include "types.h"

/* Game-side render-mode declaration; width and EFB height are signed here. */
typedef struct GameRenderMode {
    u32 tvMode;
    s16 fbWidth, efbHeight;
    u16 xfbHeight;
    u16 viXOrigin, viYOrigin, viWidth, viHeight;
    u16 padding;
    u32 xfbMode;
    u8 fieldRendering, antialiasing;
    u8 samplePattern[12][2];
    u8 verticalFilter[7];
} GameRenderMode;
extern GameRenderMode lbl_80223360;
#endif
