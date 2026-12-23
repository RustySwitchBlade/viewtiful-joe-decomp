#include "game.h"

typedef struct HandleWork { u8 pad[0x52434]; s32 handles[1]; } HandleWork;

void fn_80124064(s32, s32, s32, s32);

s32 fn_8012A2E8(s32 index, s32 a, s32 b) {
    fn_80124064(((HandleWork *)lbl_803381B0)->handles[index], 4, a, b);
    return 0;
}
