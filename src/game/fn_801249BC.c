#include "game.h"

void fn_8012587C();

void fn_801249BC(void *arg0) {
    fn_8012587C();
    (*(u8 *)((u8 *)arg0 + 0x9)) = 4;
    (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) & 0xFFEF);
}
