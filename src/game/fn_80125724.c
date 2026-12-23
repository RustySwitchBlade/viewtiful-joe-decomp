#include "game.h"

void fn_80125AD4(s32);
void fn_80125B94(s32);
s32 fn_80125F9C(s32);
void AXSetVoiceState(s32, s32);
void MIXInitChannel(s32, s32, s32, s32, s32, s32, s32, s32);

void fn_80125724(void *arg0) {
    register s16 temp_r11 asm("r11");
    s16 temp_r8;
    s32 temp_r3;

    temp_r8 = (*(s16 *)((u8 *)arg0 + 0x48));
    if (temp_r8 == 0) {
        (*(u16 *)((u8 *)arg0 + 0x46)) = (s16) ((*(u8 *)((u8 *)arg0 + 0x2A)) << 8);
    } else {
        temp_r11 = (*(u16 *)((u8 *)arg0 + 0x4A)) << 8;
        (*(u16 *)((u8 *)arg0 + 0x46)) = 0;
        (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) | 0x100);
        (*(u16 *)((u8 *)arg0 + 0x4E)) = temp_r11;
        (*(u16 *)((u8 *)arg0 + 0x4C)) = (s16) (temp_r11 / temp_r8);
    }
    fn_80125AD4(arg0);
    (*(u8 *)((u8 *)arg0 + 0x40)) = (u8) (*(u8 *)((u8 *)arg0 + 0x29));
    fn_80125B94(arg0);
    (*(s32 *)((u8 *)arg0 + 0x38)) = fn_80125F9C((s8) (*(u8 *)((u8 *)arg0 + 0x2C)));
    temp_r3 = fn_80125F9C((s8) (*(u8 *)((u8 *)arg0 + 0x2D)));
    (*(s32 *)((u8 *)arg0 + 0x3C)) = temp_r3;
    if ((*(s32 *)((u8 *)arg0 + 0x1C)) & 1) {
        MIXInitChannel((*(s32 *)((u8 *)arg0 + 0xC8)), 0, (*(s32 *)((u8 *)arg0 + 0x34)), (*(s32 *)((u8 *)arg0 + 0x38)), temp_r3, 0, (s8) (*(u8 *)((u8 *)arg0 + 0x41)), 0);
        MIXInitChannel((*(s32 *)((u8 *)arg0 + 0xCC)), 0, (*(s32 *)((u8 *)arg0 + 0x34)), (*(s32 *)((u8 *)arg0 + 0x38)), (*(s32 *)((u8 *)arg0 + 0x3C)), 0x7F, (s8) (*(u8 *)((u8 *)arg0 + 0x41)), 0);
        AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0xC8)), 1);
        AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0xCC)), 1);
        return;
    }
    MIXInitChannel((*(s32 *)((u8 *)arg0 + 0xC8)), 0, (*(s32 *)((u8 *)arg0 + 0x34)), (*(s32 *)((u8 *)arg0 + 0x38)), temp_r3, (s8) (*(u8 *)((u8 *)arg0 + 0x28)), (s8) (*(u8 *)((u8 *)arg0 + 0x41)), 0);
    AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0xC8)), 1);
}
