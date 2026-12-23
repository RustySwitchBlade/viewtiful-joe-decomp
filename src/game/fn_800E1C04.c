#include "game.h"
#include "dolphin_vi.h"

void fn_8000B6C4(void);
void fn_8000A8D8(void);
void VISetBlack(int black);
void VIFlush(void);
void GXDrawDone(void);
void GXSetCopyClear(u32* color, u32 depth);
void PADControlMotor(int channel, u32 command);
int PADRecalibrate(u32 mask);
void fn_80120964(void);
void fn_80124248(void);
void fn_800E341C(int slot);
void fn_800D9AB4(void);
void fn_800DA2FC(s8 value);
void fn_800D9B70(void);
/* Avoid ProDG's special builtin calling convention for memset. */
void* game_memset(void* ptr, int value, u32 size) __asm__("memset");
void fn_80125EE4(int a, int b);
void fn_80125EA4(void);
extern u8 lbl_803381B9;

void fn_800E1C04(void) {
    u32 color;
    u32* flags = &lbl_803381B4;
    fn_8000B6C4();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    GXDrawDone();
    fn_8000B6C4();
    fn_8000A8D8();
    color = lbl_803381B0->clearColor.word;
    GXSetCopyClear(&color, 0xFFFFFF);
    PADControlMotor(0, 2);
    PADControlMotor(1, 2);
    PADControlMotor(2, 2);
    PADControlMotor(3, 2);
    *flags = (*flags & 0x7F07E1FF) | 0x10000000;
    if (*flags & 0x10000000) {
        PADRecalibrate(0xF0000000);
        *flags &= 0xEFFFFFFF;
    }
    fn_80120964();
    fn_80124248();
    fn_800E341C(0);
    fn_800E341C(1);
    fn_800D9AB4();
    fn_800DA2FC((s8)lbl_803381B0->resetArea[0x78]);
    fn_800D9B70();
    game_memset(lbl_803381B0->resetArea, 0, 0x990);
    lbl_803381B9 = 0;
    lbl_803381B0->unkC0 = 1;
    lbl_803381B0->padC1 = 0;
    lbl_803381B0->unkD4.word = lbl_803381B0->unkD4.halves.low;
    fn_80125EE4(1, 0x78);
    fn_80125EA4();
    VISetBlack(0);
    *flags &= 0xF7FFFFFF;
}
