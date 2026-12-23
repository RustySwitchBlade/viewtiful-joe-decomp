#include "game.h"

typedef struct HandleWork { u8 pad[0x52434]; s32 handles[1]; } HandleWork;

void fn_80124064(s32, s32, s32, s32);

void fn_8012A1C0(s32 index) {
    fn_80124064(((HandleWork *)lbl_803381B0)->handles[index], 8, 0, 0);
}
