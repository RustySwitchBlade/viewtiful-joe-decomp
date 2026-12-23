#include "movie.h"
#include "game_video.h"
#include "movie_memory.h"

void* memset(void* ptr, int value, u32 size);
extern u32 lbl_803381D8;

void fn_800E4D6C(GameRenderMode* mode, void* buffer, void* end) {
    memset(lbl_80337674, 0, 0x24);
    lbl_803381D8 = 0;
    if (mode->tvMode != 4) {
        lbl_80337674->verticalScale = 1.0f;
    } else {
        lbl_80337674->verticalScale = 1.1785714626312256f;
    }
    lbl_80337674->width = (u16)mode->fbWidth;
    lbl_80337674->height = mode->xfbHeight;
    if (buffer && end) {
        fn_800E8CF0(buffer, end);
    }
}
