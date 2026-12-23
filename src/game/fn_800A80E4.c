#include "game.h"

s32 fn_800A2080(s32, s32);
void fn_800A838C(s32);
void fn_800A8484(s32);
void fn_800A84C4(s32);
void fn_800A8624(s32);
void fn_80129D10(s32, s32);

void fn_800A80E4(void *arg0) {
    s32 temp_r0;
    s32 temp_r9_2;
    u8 temp_r0_2;
    register u32 zero asm("r10") = 0;

    if ((s32) (*(s32 *)((u8 *)arg0 + 0xA18)) != (s32) (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1068)) + 0xA18))) {
        (*(u8 *)((u8 *)arg0 + 0x92)) = zero;
        __asm__ volatile("" ::: "memory");
        (*(u8 *)((u8 *)arg0 + 0x93)) = zero;
    }
    temp_r0 = (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1068)) + 0xA18));
    switch ((u32) temp_r0) {
    case 0:
    default:
        if ((u32) ((*(u8 *)((u8 *)arg0 + 0x91)) - 2) <= 1U) {
            fn_800A8484(arg0);
        } else if ((u8) ((*(u8 *)((u8 *)arg0 + 0x91)) - 4) <= 1U) {
            fn_800A84C4(arg0);
        }
        break;
    case 1:
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) {
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
        }
        temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x91));
        if ((temp_r0_2 <= 1U) || ((s32) temp_r0_2 == 6) || ((s32) temp_r0_2 == 8)) {
            fn_800A838C(arg0);
        } else {
            temp_r9_2 = (*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x20;
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = temp_r9_2;
            (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFEFFF);
            fn_800A8624(arg0);
        }
        break;
    
    case 2:
        fn_800A2080(arg0, 0);
        fn_80129D10(0, 0x70);
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
        break;
    }
    (*(s32 *)((u8 *)arg0 + 0xA18)) = (s32) (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1068)) + 0xA18));
}
