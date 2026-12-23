#include "game.h"

void fn_8018B6EC(void *, u16);
void fn_8018B7DC(s32, u16);

void fn_8018B828(s32 arg0, void *arg1) {
    fn_8018B6EC(arg0, (*(u16 *)((u8 *)arg1 + 0x6)));
    fn_8018B7DC(arg0, (*(u16 *)((u8 *)arg1 + 0x8)));
}
