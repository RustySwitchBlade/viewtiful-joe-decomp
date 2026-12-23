#include "game.h"


void fn_800A86C8(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x93)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 5.0f;
}
