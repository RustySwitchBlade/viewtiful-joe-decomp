#include "game.h"

void fn_80121F50(s32);
void fn_80122018(s32);
void fn_801220D0(s32);
void fn_80122374(s32);
void *fn_80125F9C(s32);
void AXSetVoiceState(s32, s32);
void MIXSetInput(s32, s32);
void MIXSetAuxA(s32, s32);
void MIXSetAuxB(s32, s32);
void MIXSetPan(s32, s32);
void MIXSetSPan(s32, s32);

void fn_8012221C(void *arg0) {
    s32 temp_r9;
    u16 temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r9 = (*(u16 *)((u8 *)arg0 + 0xA)) & 0x20;
    if (temp_r9 != 0) {
        temp_r3 = fn_80125F9C(0);
        (*(s32 *)((u8 *)arg0 + 0x40)) = temp_r3;
        MIXSetInput((*(s32 *)((u8 *)arg0 + 0x10)), temp_r3);
        AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0x10)), 0);
    }
    temp_r0 = (*(u16 *)((u8 *)arg0 + 0xA));
    if (temp_r0 & 0x40) {
        (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) (temp_r0 | 1);
        AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0x10)), 1);
    }
    if ((*(u16 *)((u8 *)arg0 + 0xA)) & 1) {
        fn_80121F50(arg0);
        fn_80122018(arg0);
        if ((*(u16 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x10)) + 0x146)) != 0) {
            MIXSetInput((*(s32 *)((u8 *)arg0 + 0x10)), (*(s32 *)((u8 *)arg0 + 0x40)));
        }
    }
    if ((*(u16 *)((u8 *)arg0 + 0xA)) & 2) {
        fn_801220D0(arg0);
        MIXSetPan((*(s32 *)((u8 *)arg0 + 0x10)), (s8) (*(u8 *)((u8 *)arg0 + 0x76)));
        MIXSetSPan((*(s32 *)((u8 *)arg0 + 0x10)), (s8) (*(u8 *)((u8 *)arg0 + 0x78)));
    }
    if ((*(u16 *)((u8 *)arg0 + 0xA)) & 4) {
        temp_r3_2 = fn_80125F9C((s8) (*(u8 *)((u8 *)arg0 + 0x79)));
        (*(s32 *)((u8 *)arg0 + 0x44)) = temp_r3_2;
        MIXSetAuxA((*(s32 *)((u8 *)arg0 + 0x10)), temp_r3_2);
    }
    if ((*(u16 *)((u8 *)arg0 + 0xA)) & 8) {
        temp_r3_3 = fn_80125F9C((s8) (*(u8 *)((u8 *)arg0 + 0x7A)));
        (*(s32 *)((u8 *)arg0 + 0x48)) = temp_r3_3;
        MIXSetAuxB((*(s32 *)((u8 *)arg0 + 0x10)), temp_r3_3);
    }
    if ((*(u16 *)((u8 *)arg0 + 0xA)) & 0x10) {
        fn_80122374(arg0);
    }
    (*(u16 *)((u8 *)arg0 + 0xA)) = 0U;
}
