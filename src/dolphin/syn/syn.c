/* The Dolphin SDK's SYN library, syn.c: the list of synthesizers and their set-up. */
#include "dolphin/__syn.h"

SYNSYNTH* __SYNSynthList;

static void __SYNAddSynthToList(SYNSYNTH* synth) {
    BOOL old = OSDisableInterrupts();

    if (__SYNSynthList) {
        synth->next = __SYNSynthList;
    } else {
        synth->next = NULL;
    }
    __SYNSynthList = synth;
    OSRestoreInterrupts(old);
}

static void __SYNRemoveSynthFromList(SYNSYNTH* synth) {
    SYNSYNTH* tempHead;
    SYNSYNTH* tempTail;
    SYNSYNTH* tempSynth;
    BOOL old;

    old = OSDisableInterrupts();
    tempHead = NULL;
    tempTail = NULL;
    for (tempSynth = __SYNSynthList; tempSynth; tempSynth = tempSynth->next) {
        if (tempSynth != synth) {
            if (tempHead) {
                tempTail->next = tempSynth;
                tempTail = tempSynth;
            } else {
                tempHead = tempTail = tempSynth;
            }
        }
    }
    if (tempTail) {
        tempTail->next = NULL;
    }
    __SYNSynthList = tempHead;
    OSRestoreInterrupts(old);
}

void SYNInit(void) {
    int i;

    for (i = 0; i < AX_MAX_VOICES; i++) {
        __SYNVoice[i].synth = NULL;
    }
    __SYNSynthList = NULL;
}

void SYNRunAudioFrame(void) {
    int i;
    SYNSYNTH* synth;

    for (i = 0; i < AX_MAX_VOICES; i++) {
        __SYNServiceVoice(i);
    }
    for (synth = __SYNSynthList; synth; synth = synth->next) {
        __SYNRunInputBufferEvents(synth);
    }
}

void SYNInitSynth(SYNSYNTH* synth, void* wavetable, u32 aramBase, u32 zeroBase, u32 priorityVoiceAlloc,
                  u32 priorityNoteOn, u32 priorityNoteRelease) {
    u32* p;
    u32 midiChannel;
    u32 noteNumber;

    p = wavetable;
    synth->percussiveInst = (void*)((u32)wavetable + *p);
    p += 1;
    synth->melodicInst = (void*)((u32)wavetable + *p);
    p += 1;
    synth->region = (void*)((u32)wavetable + *p);
    p += 1;
    synth->art = (void*)((u32)wavetable + *p);
    p += 1;
    synth->sample = (void*)((u32)wavetable + *p);
    p += 1;
    synth->adpcm = (void*)((u32)wavetable + *p);
    p += 1;
    synth->aramBaseWord = aramBase >> 1;
    synth->aramBaseByte = aramBase;
    synth->aramBaseNibble = aramBase << 1;
    synth->zeroBaseWord = zeroBase >> 1;
    synth->zeroBaseByte = zeroBase;
    synth->zeroBaseNibble = zeroBase << 1;
    synth->priorityVoiceAlloc = priorityVoiceAlloc;
    synth->priorityNoteOn = priorityNoteOn;
    synth->priorityNoteRelease = priorityNoteRelease;
    synth->masterVolume = 0;
    __SYNResetAllControllers(synth);
    synth->inputPosition = &synth->input[0][0];
    synth->inputCounter = 0;
    synth->notes = 0;
    for (midiChannel = 0; midiChannel < 16; midiChannel++) {
        for (noteNumber = 0; noteNumber < 16; noteNumber++) {
            synth->keyGroup[midiChannel][noteNumber] = NULL;
        }
    }
    for (midiChannel = 0; midiChannel < 16; midiChannel++) {
        for (noteNumber = 0; noteNumber < 128; noteNumber++) {
            synth->voice[midiChannel][noteNumber] = NULL;
        }
    }
    __SYNAddSynthToList(synth);
}

void SYNQuitSynth(SYNSYNTH* synth) {
    int i;
    BOOL old;
    SYNVOICE* voice;

    old = OSDisableInterrupts();
    if (synth->notes) {
        for (i = 0; i < AX_MAX_VOICES; i++) {
            voice = &__SYNVoice[i];
            if (voice->synth == synth) {
                MIXReleaseChannel(voice->axvpb);
                AXFreeVoice(voice->axvpb);
                voice->synth = NULL;
            }
        }
    }
    __SYNRemoveSynthFromList(synth);
    OSRestoreInterrupts(old);
}

void SYNMidiInput(SYNSYNTH* synth, u8* input) {
    u8* src;

    src = input;
    *synth->inputPosition = *src;
    synth->inputPosition += 1;
    src += 1;
    *synth->inputPosition = *src;
    synth->inputPosition += 1;
    src += 1;
    *synth->inputPosition = *src;
    synth->inputPosition += 1;
    src += 1;
    synth->inputCounter++;
}

void SYNSetMasterVolume(SYNSYNTH* synth, s32 dB) {
    synth->masterVolume = dB << 16;
}

u32 SYNGetActiveNotes(SYNSYNTH* synth) {
    return synth->notes;
}

/* The original object ends with the constants of two sqrt inlines from math.h that nothing in
   it calls, as the AX and AXFX files do. Kept by hand so .sdata2 is whole. */
#pragma push
#pragma force_active on
const double __syn_sqrt_half_0 = 0.5;
const double __syn_sqrt_three_0 = 3.0;
const double __syn_sqrt_half_1 = 0.5;
const double __syn_sqrt_three_1 = 3.0;
#pragma pop
