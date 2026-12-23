#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_801263E4(void *, s32);
void *fn_80121CEC(void);
void fn_80121C04(void *);
void *AXAcquireVoice(u32 priority, void (*callback)(void *), u32 userContext);
void fn_80121404(void *voice, void *slot, void *sound, s32 flag);
void fn_80121470(void *, void *);
void fn_80121508(void *);
void fn_80121648(void *, void *, void *);
void fn_80121750(void *, void *, void *);
void fn_801217C4(void *, void *, void *);
void fn_8012185C(void *, void *, void *);
void fn_801218F8(void *, void *);
void MIXInitChannel(void *axvpb, u32 mode, s32 input, s32 auxA, s32 auxB, s32 pan, s32 span, s32 fader);
void AXSetVoiceState(void *axvpb, u16 state);

void fn_80121294(void *owner, void *program, void *note)
{
    s32 group;
    void *entry;
    void *voice;
    s32 g = AT(s8, note, 0x1A);
    if (g >= 0) {
        group = g;
    } else {
        group = AT(s8, program, 4);
    }
    entry = fn_801263E4(program, group);
    if (entry == NULL) {
        return;
    }
    voice = fn_80121CEC();
    if (voice == NULL) {
        return;
    }
    AT(void *, voice, 0x10) = AXAcquireVoice(0x1E, fn_80121C04, 0);
    if (AT(void *, voice, 0x10) == NULL) {
        return;
    }
    fn_80121404(entry, voice, note, group);
    if (AT(u16, program, 0x16) & 1) {
        AT(u8, voice, 9) = 0;
    } else {
        AT(u8, voice, 9) = 1;
    }
    AT(s32, voice, 0x18) = AT(s32, owner, 0x10);
    AT(s32, voice, 0x1C) = AT(s32, owner, 8);
    AT(void *, voice, 0x20) = program;
    fn_80121470(voice, program);
    fn_80121508(voice);
    fn_80121648(voice, note, program);
    fn_80121750(voice, note, program);
    fn_801217C4(voice, note, program);
    fn_8012185C(voice, note, program);
    fn_801218F8(voice, note);
    AT(s32, entry, 0x10) = AT(s32, voice, 0x64);
    MIXInitChannel(AT(void *, voice, 0x10), 0, AT(s32, voice, 0x40), AT(s32, voice, 0x44), AT(s32, voice, 0x48),
                   AT(s8, voice, 0x76), AT(s8, voice, 0x78), 0);
    AXSetVoiceState(AT(void *, voice, 0x10), 1);
}
