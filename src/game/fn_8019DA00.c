#include "game.h"

void fn_800C46C4(void);
void fn_8019DA58(void);
extern u8 lbl_8024A9DC[];
extern void *lbl_80338244;

void TitleUpdate(void *arg0) {
    ((void (**)(void *))lbl_8024A9DC)[(s8) (*(u8 *)((u8 *)lbl_80338244 + 0x0))](arg0);
    if (!((*(s32 *)((u8 *)lbl_80338244 + 0x34)) & 1)) {
        fn_8019DA58();
    }
    fn_800C46C4();
}
