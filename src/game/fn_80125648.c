#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_801262CC(u8 *, s8);
void *AXAcquireVoice(u32, void *, u32);
void OSReport(const char *, ...);

s32 fn_80125648(u8 *s, s8 ch)
{
    void *v;

    v = fn_801262CC(s, ch);
    if (v == 0) {
        OSReport("STR SND_VOICE L is not available\n");
        return 1;
    }
    AT(void *, s, 0xC0) = v;
    if ((AT(void *, s, 0xC8) = AXAcquireVoice(0x1F, 0, 0)) == 0) {
        OSReport("STR AX_VOICE_L is not available\n");
        return 1;
    }
    if (AT(u32, s, 0x1C) & 2) {
        goto ok;
    }
    v = fn_801262CC(s, ch + 1);
    if (v == 0) {
        OSReport("STR SND_VOICE R is not available\n");
        return 1;
    }
    AT(void *, s, 0xC4) = v;
    if ((AT(void *, s, 0xCC) = AXAcquireVoice(0x1F, 0, 0)) == 0) {
        goto fail;
    }
ok:
    return 0;
fail:
    OSReport("STR AX_VOICE_R is not available\n");
    return 1;
}
