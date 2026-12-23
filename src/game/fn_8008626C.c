#include "game.h"

void fn_80005490(s32);
void fn_8012A78C(s32);
void fn_8019CAC0(s32);

void fn_8008626C(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x274)) = 0xFF;
    (*(u8 *)((u8 *)arg0 + 0x275)) = 0xFF;
    (*(u8 *)((u8 *)arg0 + 0x276)) = 0xFF;
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0xFF;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFEF);
    fn_8012A78C(arg0 + 0xB34);
    fn_8012A78C(arg0 + 0xB38);
    fn_80005490((*(s16 *)((u8 *)arg0 + 0x79A)));
    (*(s16 *)((u8 *)arg0 + 0x79A)) = -1;
    fn_8019CAC0((*(s32 *)((u8 *)arg0 + 0xFE0)));
    (*(s32 *)((u8 *)arg0 + 0xFE0)) = 0;
}
