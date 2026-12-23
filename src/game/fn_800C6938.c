#include "game.h"

void fn_800C49D4();

void fn_800C6938(void *arg0) {
    fn_800C49D4();
    if ((s32) (*(u8 *)((u8 *)arg0 + 0xCA)) == 0) {
        (*(s32 *)((u8 *)arg0 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) 2.0f;
        (*(f32 *)((u8 *)arg0 + 0x9C)) = (f32) 0.03f;
    }
    (*(u8 *)((u8 *)arg0 + 0xA4)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA4)) + 1);
}
