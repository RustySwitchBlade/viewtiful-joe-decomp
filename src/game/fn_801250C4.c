#include "game.h"

void AXSetVoiceLoop(s32, s32);
void AXSetVoiceLoopAddr(s32, s32);
void AXSetVoiceEndAddr(s32, s32);
extern s32 lbl_802D95CC[];

void fn_801250C4(void *arg0) {
    s32 temp_r30;
    s32 temp_r9;

    temp_r9 = lbl_802D95CC[0] * 2;
    (*(u8 *)((u8 *)arg0 + 0x9)) = 3;
    temp_r30 = temp_r9 + 2;
    AXSetVoiceLoop((*(s32 *)((u8 *)arg0 + 0xC8)), 0);
    AXSetVoiceLoopAddr((*(s32 *)((u8 *)arg0 + 0xC8)), temp_r30);
    AXSetVoiceEndAddr((*(s32 *)((u8 *)arg0 + 0xC8)), (*(s32 *)((u8 *)arg0 + 0xB4)));
    if (!((*(s32 *)((u8 *)arg0 + 0x1C)) & 2)) {
        AXSetVoiceLoop((*(s32 *)((u8 *)arg0 + 0xCC)), 0);
        AXSetVoiceLoopAddr((*(s32 *)((u8 *)arg0 + 0xCC)), temp_r30);
        AXSetVoiceEndAddr((*(s32 *)((u8 *)arg0 + 0xCC)), (*(s32 *)((u8 *)arg0 + 0xB8)));
    }
}
