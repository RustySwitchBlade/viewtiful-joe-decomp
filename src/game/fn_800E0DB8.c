#include "types.h"

int fn_8000ACF8(void);
int fn_8000B844(s32 handle, int a, int b, int c);
void fn_800C468C(int a);
void fn_800C4898(void* data, int a);
void* fn_800E1464(void* archive, u32 id, u32* outSize);

extern volatile s32 lbl_803381A8;

int fn_800E0DB8(void) {
    if (fn_8000ACF8() < 0) {
        return 0;
    }
    /* A while that acts as an if, as in fn_80008058; a plain if does not match. */
    while (fn_8000B844(lbl_803381A8, 0, 0, 0) != 1) {
        return 0;
    }
    fn_800C468C(0);
    fn_800C4898(fn_800E1464((void*)0x811F8000, 2, 0), 1);
    return 1;
}
