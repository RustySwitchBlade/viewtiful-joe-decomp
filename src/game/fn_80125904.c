#include "game.h"

void fn_80125AD4();
void AXSetVoiceState(s32, s32);
void MIXSetInput(s32, s32);

void fn_80125904(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) | 0x200);
    fn_80125AD4();
    MIXSetInput((*(s32 *)((u8 *)arg0 + 0xC8)), (*(s32 *)((u8 *)arg0 + 0x34)));
    AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0xC8)), 1);
    if (!((*(s32 *)((u8 *)arg0 + 0x1C)) & 2)) {
        MIXSetInput((*(s32 *)((u8 *)arg0 + 0xCC)), (*(s32 *)((u8 *)arg0 + 0x34)));
        AXSetVoiceState((*(s32 *)((u8 *)arg0 + 0xCC)), 1);
    }
}
