#include "game.h"

typedef struct HandleWork { u8 pad[0x52434]; s32 handles[1]; } HandleWork;
#define HANDLES (((HandleWork *)lbl_803381B0)->handles)

s32 fn_801242F0(s32);

s32 fn_8012A200(s32 index) {
    if (fn_801242F0(HANDLES[index]) != 0) {
        return 0;
    }
    HANDLES[index] = 0;
    return 1;
}
