#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80125AD4(void *);
void MIXSetInput(void *, s32);
void AXSetVoiceState(void *, u16);

void fn_8012587C(void *stream)
{
    AT(u16, stream, 0x46) = 0;
    fn_80125AD4(stream);
    if (AT(u16, AT(void *, stream, 0xC8), 0x146) != 0) {
        MIXSetInput(AT(void *, stream, 0xC8), AT(s32, stream, 0x34));
        AXSetVoiceState(AT(void *, stream, 0xC8), 0);
    }
    if (AT(u32, stream, 0x1C) & 2) return;
    if (AT(u16, AT(void *, stream, 0xCC), 0x146) != 0) {
        MIXSetInput(AT(void *, stream, 0xCC), AT(s32, stream, 0x34));
        AXSetVoiceState(AT(void *, stream, 0xCC), 0);
    }
}
