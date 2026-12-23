#include "game.h"

void fn_800A3E34(s32, s32, s32, s32, s32, s32);
void fn_800DDA94(s32, s32, s32);
extern u8 lbl_8021C298[];

typedef struct { u32 h:15; u32 b10000:1; u32 b8000:1; u32 x:1; u32 b3000:2; u32 y:1; u32 b700:3; u32 low:8; } Flags8C;
void fn_80093690(void *arg0) {
    fn_800A3E34(arg0, 0x3E8, 8, 1, 0x64, 0);
    ((Flags8C*)((u8*)arg0+0x8C))->b700 = 0; ((Flags8C*)((u8*)arg0+0x8C))->b3000 = 0; ((Flags8C*)((u8*)arg0+0x8C))->b10000 = 1; ((Flags8C*)((u8*)arg0+0x8C))->b8000 = 1;
    fn_800DDA94(arg0, lbl_8021C298, 1);
    (*(s32 *)((u8 *)arg0 + 0x178)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x178)) | 0x200);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
