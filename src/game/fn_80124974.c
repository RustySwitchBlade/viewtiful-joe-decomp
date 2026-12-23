#include "game.h"

void DVDCancelAsync(void *, s32);
void fn_801249BC(void *);

void fn_80124974(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x96)) != 0) {
        DVDCancelAsync(arg0 + 0xD0, 0);
    }
    fn_801249BC(arg0);
}
