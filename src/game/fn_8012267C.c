#include "game.h"

s32 OSEnableInterrupts();
void OSRestoreInterrupts(s32);
void fn_80120B00();
void fn_80122AB8();
void fn_80124354();
void MIXUpdateSettings();
void AXARTServiceSounds();
void SYNRunAudioFrame();
void SEQRunAudioFrame();
extern s32 lbl_802D95C0[];

void fn_8012267C(void) {
    s32 temp_r30;

    temp_r30 = OSEnableInterrupts();
    fn_80120B00();
    fn_80124354();
    fn_80122AB8();
    SEQRunAudioFrame();
    SYNRunAudioFrame();
    AXARTServiceSounds();
    MIXUpdateSettings();
    lbl_802D95C0[0] += 1;
    OSRestoreInterrupts(temp_r30);
}
