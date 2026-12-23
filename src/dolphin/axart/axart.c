/* The Dolphin SDK's AXART library, axart.c: the list of sounds. Only what the game's binary
   contains is here; the original linker dropped the rest of the library. */
#include "dolphin/axart.h"
#include "dolphin/mix.h"
#include "dolphin/os/OS.h"

static AXART_SOUND* __AXARTSoundList;

void AXARTInit(void) {
    __AXARTSoundList = NULL;
    AXARTSet3DDistanceScale(40.0f);
    AXARTSet3DDopplerScale(20.0f);
}

void AXARTServiceSounds(void) {
    AXART_SOUND* sound;

    for (sound = __AXARTSoundList; sound; sound = sound->next) {
        AXARTServiceSound(sound);
    }
}

/* A constant of AXARTInitSound, which the linker dropped, is still in the original's
   .sdata2 at this point (0x80339878). Kept by hand so the section is whole. */
#pragma push
#pragma force_active on
const double __axart_u32_to_f32 = 4503599627370496.0;
#pragma pop

/* Nothing in the game's binary calls or points to AXARTAddSound, yet the original contains
   it (0x801DC1C4) while the library's other unused functions are gone. Why the original
   linker kept this one is not known. Our link drops it unless it is forced. */
#pragma push
#pragma force_active on
void AXARTAddSound(AXART_SOUND* sound) {
    AXART_ART* articulator;
    AXVPB* axvpb;
    s32 cents;
    s32 atten;
    s32 auxA;
    s32 auxB;
    f32 pitch;
    u8 pan;
    u8 span;
    u8 src;
    u16 itdL;
    u16 itdR;
    BOOL old;

    AXSetVoiceItdOn(sound->axvpb);
    cents = atten = auxA = auxB = 0;
    pitch = sound->sampleRate / 32000.0f;
    pan = 64;
    span = 127;
    src = 1;
    itdL = itdR = 0;
    articulator = sound->articulators;
    while (articulator) {
        switch (articulator->type) {
        case AXART_TYPE_3D:
            AXART3DSound((AXART_3D*)articulator);
            pan = ((AXART_3D*)articulator)->pan;
            span = ((AXART_3D*)articulator)->span;
            itdL = ((AXART_3D*)articulator)->itdL;
            itdR = ((AXART_3D*)articulator)->itdR;
            src = ((AXART_3D*)articulator)->src;
            pitch += ((AXART_3D*)articulator)->pitch;
            atten += ((AXART_3D*)articulator)->attenuation;
            break;
        case AXART_TYPE_PANNING:
            pan = ((AXART_PANNING*)articulator)->pan;
            span = ((AXART_PANNING*)articulator)->span;
            break;
        case AXART_TYPE_ITD:
            itdL = ((AXART_ITD*)articulator)->itdL;
            itdR = ((AXART_ITD*)articulator)->itdR;
            break;
        case AXART_TYPE_SRC:
            src = ((AXART_SRC*)articulator)->src;
            break;
        case AXART_TYPE_PITCH:
            cents += ((AXART_PITCH*)articulator)->cents;
            break;
        case AXART_TYPE_PITCH_ENV:
            cents += ((AXART_PITCH_ENV*)articulator)->cents;
            break;
        case AXART_TYPE_PITCH_MOD:
            cents += (s32)(((AXART_PITCH_MOD*)articulator)->cents * ((AXART_PITCH_MOD*)articulator)->lfo.output);
            break;
        case AXART_TYPE_VOLUME:
            atten += ((AXART_VOLUME*)articulator)->attenuation;
            break;
        case AXART_TYPE_AUX_A_VOLUME:
            auxA += ((AXART_AUXA_VOLUME*)articulator)->attenuation;
            break;
        case AXART_TYPE_AUX_B_VOLUME:
            auxB += ((AXART_AUXB_VOLUME*)articulator)->attenuation;
            break;
        case AXART_TYPE_VOLUME_ENV:
            atten += ((AXART_VOLUME_ENV*)articulator)->attenuation;
            break;
        case AXART_TYPE_AUX_A_VOLUME_ENV:
            auxA += ((AXART_AUXA_VOLUME_ENV*)articulator)->attenuation;
            break;
        case AXART_TYPE_AUX_B_VOLUME_ENV:
            auxB += ((AXART_AUXB_VOLUME_ENV*)articulator)->attenuation;
            break;
        case AXART_TYPE_VOLUME_MOD:
            atten += (s32)(((AXART_VOLUME_MOD*)articulator)->attenuation * ((AXART_VOLUME_MOD*)articulator)->lfo.output);
            break;
        case AXART_TYPE_AUX_A_VOLUME_MOD:
            auxA += (s32)(((AXART_AUXA_VOLUME_MOD*)articulator)->attenuation *
                          ((AXART_AUXA_VOLUME_MOD*)articulator)->lfo.output);
            break;
        case AXART_TYPE_AUX_B_VOLUME_MOD:
            auxB += (s32)(((AXART_AUXB_VOLUME_MOD*)articulator)->attenuation *
                          ((AXART_AUXB_VOLUME_MOD*)articulator)->lfo.output);
            break;
        }
        articulator = articulator->next;
    }
    pitch *= AXARTCents(cents >> 16);
    axvpb = sound->axvpb;
    AXSetVoiceSrcType(axvpb, src);
    AXSetVoiceSrcRatio(axvpb, pitch);
    AXSetVoiceItdTarget(axvpb, itdL, itdR);
    MIXInitChannel(sound->axvpb, 0, atten >> 16, auxA, auxB, pan, span, 0);
    old = OSDisableInterrupts();
    if (__AXARTSoundList) {
        __AXARTSoundList->prev = sound;
        sound->next = __AXARTSoundList;
    } else {
        sound->next = NULL;
    }
    sound->prev = NULL;
    __AXARTSoundList = sound;
    OSRestoreInterrupts(old);
}
#pragma pop

/* Two more constants of dropped functions, AXARTInitLfo and AXARTInitArt3D
   (0x80339890..0x80339898). */
#pragma push
#pragma force_active on
const f32 __axart_0 = 0.0f;
const f32 __axart_1 = 1.0f;
#pragma pop
