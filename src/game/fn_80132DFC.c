#include "game.h"
extern u8 lbl_8023D368[];
extern u8 lbl_8023D450[];
extern u8 lbl_8023D5AC[];
typedef void (*DispatchFn)(void *, s32, void *, void *, s32);
void fn_80132DFC(void *object) {
    s32 index = lbl_8023D450[0xA];
    DispatchFn fn = *(DispatchFn *)(lbl_8023D5AC + index * 4);
    fn(object, 0, lbl_8023D450, lbl_8023D368, 0);
    *((u8 *)object + 0x90) = 1;
}
