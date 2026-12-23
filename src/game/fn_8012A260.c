#include "game.h"

typedef struct HandleWork { u8 pad[0x52434]; s32 handles[1]; } HandleWork;
#define HANDLES (((HandleWork *)lbl_803381B0)->handles)

void fn_80124064(s32, s32, s32, s32);
s32 fn_801242F0(s32);
void fn_800E3330(s32);

void fn_8012A260(s32 index) {
    fn_80124064(HANDLES[index], 8, 0, 0);
    while (fn_801242F0(HANDLES[index])) {
        fn_800E3330(1);
    }
    HANDLES[index] = 0;
}
