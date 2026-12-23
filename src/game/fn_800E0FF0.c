/* Polls the file read that fn_800E0E7C started. When fn_8000B844 reports 1, adds the two sizes, rounded
 * up to 32 bytes, to heapTop and unk584, clears lbl_803381AC and returns 1; otherwise returns 0.
 */
#include "types.h"

#define ALIGN32(x) (((x) + 31) & ~31)

typedef struct {
    u8 pad0[0x580];
    u32 heapTop;
    u32 unk584;
} Game;

extern Game *lbl_803381B0;
extern volatile s32 lbl_803381A0;
extern volatile u8 lbl_803381AC;

s32 fn_8000ACF8(void);
s32 fn_8000AD08(void);
s32 fn_8000B844(s32, s32, s32, s32);

s32 fn_800E0FF0(void)
{
    s32 size580 = fn_8000ACF8();
    s32 size584 = fn_8000AD08();

    if (size580 < 0 || size584 < 0) {
        return 0;
    }
    /* A while that acts as an if, as in fn_80008058; a plain if does not match. */
    while (fn_8000B844(lbl_803381A0, 0, 0, 0) != 1) {
        return 0;
    }
    lbl_803381B0->heapTop += ALIGN32(size580);
    lbl_803381B0->unk584 += ALIGN32(size584);
    lbl_803381AC = 0;
    return 1;
}
