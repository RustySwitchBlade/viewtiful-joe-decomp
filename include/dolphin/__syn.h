/* What the SYN library's files share with each other. */
#ifndef DOLPHIN_SYN_INTERNAL_H
#define DOLPHIN_SYN_INTERNAL_H

#include "dolphin/syn.h"
#include "dolphin/mix.h"
#include "dolphin/os/OS.h"

extern SYNSYNTH* __SYNSynthList;
extern f32 __SYNn128[128];
extern s32 __SYNVolumeAttenuation[128];
extern s32 __SYNAttackAttnTable[100];
extern SYNVOICE __SYNVoice[AX_MAX_VOICES];

void __SYNSetController(SYNSYNTH* synth, u8 midiChannel, u8 function, u8 value);
void __SYNResetController0(SYNSYNTH* synth, u8 midiChannel);
void __SYNResetController(SYNSYNTH* synth, u8 midiChannel);
void __SYNResetAllControllers(SYNSYNTH* synth);
void __SYNRunInputBufferEvents(SYNSYNTH* synth);
s32 __SYNGetEnvelopeTime(s32 scale, s32 mod, u8 key);
void __SYNSetupVolumeEnvelope(SYNVOICE* voice);
void __SYNSetupPitchEnvelope(SYNVOICE* voice);
void __SYNRunVolumeEnvelope(SYNVOICE* voice);
void __SYNRunPitchEnvelope(SYNVOICE* voice);
void __SYNSetupLfo(SYNVOICE* voice);
void __SYNRunLfo(SYNVOICE* voice);
void __SYNSetupVolume(SYNVOICE* voice);
void __SYNSetupPan(SYNVOICE* voice);
s32 __SYNGetVoiceInput(SYNVOICE* voice);
s32 __SYNGetVoiceFader(SYNVOICE* voice);
void __SYNUpdateMix(SYNVOICE* voice);
f32 __SYNGetRelativePitch(SYNVOICE* voice);
void __SYNSetupPitch(SYNVOICE* voice);
void __SYNSetupSrc(SYNVOICE* voice);
void __SYNUpdateSrc(SYNVOICE* voice);
void __SYNSetupSample(SYNVOICE* voice);
void __SYNClearVoiceReferences(void* p);
void __SYNSetVoiceToRelease(SYNVOICE* voice, u32 priority);
void __SYNServiceVoice(int i);
int __SYNGetWavetableData(SYNVOICE* voice);

#endif
