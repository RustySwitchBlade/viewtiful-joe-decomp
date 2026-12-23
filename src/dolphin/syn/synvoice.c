/* The Dolphin SDK's SYN library, synvoice.c: the voices and their once-a-frame service. */
#include "dolphin/__syn.h"

SYNVOICE __SYNVoice[AX_MAX_VOICES];

void __SYNClearVoiceReferences(void* p) {
    AXVPB* axvpb;
    SYNSYNTH* synth;
    SYNVOICE* voice;

    axvpb = p;
    synth = (void*)axvpb->userContext;
    voice = &__SYNVoice[axvpb->index];
    MIXReleaseChannel(axvpb);
    if (voice->keyGroup) {
        synth->keyGroup[voice->midiChannel][voice->keyGroup] = NULL;
    }
    if (synth->voice[voice->midiChannel][voice->keyNum] == voice) {
        synth->voice[voice->midiChannel][voice->keyNum] = NULL;
    }
    voice->synth = NULL;
    synth->notes--;
}

void __SYNSetVoiceToRelease(SYNVOICE* voice, u32 priority) {
    voice->veState = 3;
    voice->peState = 3;
    AXSetVoicePriority(voice->axvpb, priority);
}

void __SYNServiceVoice(int i) {
    SYNVOICE* voice;
    SYNSYNTH* synth;

    voice = &__SYNVoice[i];
    synth = voice->synth;
    if (synth) {
        if (voice->type == 0 && voice->axvpb->pb.state == 0) {
            if (voice->keyGroup) {
                voice->synth->keyGroup[voice->midiChannel][voice->keyGroup] = NULL;
            }
            if (synth->voice[voice->midiChannel][voice->keyNum] == voice) {
                synth->voice[voice->midiChannel][voice->keyNum] = NULL;
            }
            voice->veState = 4;
        }
        __SYNRunVolumeEnvelope(voice);
        if (voice->veState == 4) {
            if (voice->keyGroup) {
                voice->synth->keyGroup[voice->midiChannel][voice->keyGroup] = NULL;
            }
            voice->synth = NULL;
            MIXReleaseChannel(voice->axvpb);
            AXFreeVoice(voice->axvpb);
            synth->notes--;
            return;
        }
        __SYNRunLfo(voice);
        __SYNRunPitchEnvelope(voice);
        __SYNUpdateMix(voice);
        __SYNUpdateSrc(voice);
    }
}

/* The original object ends with the constants of two sqrt inlines from math.h that nothing in
   it calls, as the AX and AXFX files do. Kept by hand so .sdata2 is whole. */
#pragma push
#pragma force_active on
const double __synvoice_sqrt_half_0 = 0.5;
const double __synvoice_sqrt_three_0 = 3.0;
const double __synvoice_sqrt_half_1 = 0.5;
const double __synvoice_sqrt_three_1 = 3.0;
#pragma pop
