#include "game.h"

/* Parameter blocks of the AX library, as in dolphin/ax.h. */
typedef struct AXPBADDR {
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
} AXPBADDR;

typedef struct AXPBADPCM {
    u16 a[8][2];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
} AXPBADPCM;

typedef struct AXPBSRC {
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
} AXPBSRC;

typedef struct AXPBADPCMLOOP {
    u16 loop_pred_scale;
    u16 loop_yn1;
    u16 loop_yn2;
} AXPBADPCMLOOP;

typedef struct SoundSample {
    u8 pad0[2];
    u16 rate;
    u32 offset;
    u32 length;
} SoundSample;

typedef struct SoundSplit {
    u8 key;
    u8 pad1;
    s16 tune;
    u8 pad4[4];
    u32 loopStart;
    u32 loopLength;
} SoundSplit;

typedef struct SoundAdpcm {
    u16 coef[8][2];
    u16 gain;
    u16 predScale;
    u16 yn1;
    u16 yn2;
    u16 loopPredScale;
    u16 loopYn1;
    u16 loopYn2;
} SoundAdpcm;

typedef struct SoundVoice {
    u8 pad0[0x10];
    void *voice;
    u8 pad14[4];
    u32 base;
    u8 pad1C[0x10];
    SoundSplit *split;
    u8 pad30[4];
    SoundSample *sample;
    SoundAdpcm *adpcm;
    f32 rate;
    u8 pad40[0x34];
    s16 pitch;
} SoundVoice;

typedef struct SoundRequest {
    u8 pad0[8];
    u16 block;
    u16 request;
} SoundRequest;

f64 __ieee754_pow(f64 x, f64 y);
void OSReport(const char *format, ...);

void AXSetVoiceAddr(void *voice, AXPBADDR *addr);
void AXSetVoiceAdpcm(void *voice, AXPBADPCM *adpcm);
void AXSetVoiceAdpcmLoop(void *voice, AXPBADPCMLOOP *loop);
void AXSetVoiceSrc(void *voice, AXPBSRC *src);
void AXSetVoiceSrcType(void *voice, u32 type);

extern u32 lbl_802D95CC[];

/* A frame of 14 samples takes 16 nibbles. */
#define SAMPLES_TO_NIBBLES(n) ((n) / 14 * 16 + (n) % 14)

/* Sets an AX voice's sample addresses, ADPCM coefficients and resampling ratio. */
void fn_801218F8(SoundVoice *self, SoundRequest *request)
{
    AXPBADDR addr;
    AXPBSRC src;
    AXPBADPCM adpcm;
    AXPBADPCMLOOP loop;
    SoundSplit *split;
    SoundSample *sample;
    SoundAdpcm *info;
    u32 start;
    u32 loopLength;
    u32 loopStart;
    u32 end;
    u32 ratio;
    f32 rate;

    split = self->split;
    sample = self->sample;
    info = self->adpcm;
    start = self->base * 2 + sample->offset;
    start += 2;
    loopLength = split->loopLength;
    if (loopLength == 0) {
        loopStart = lbl_802D95CC[0] * 2 + 2;
        end = start + SAMPLES_TO_NIBBLES(sample->length);
        addr.loopFlag = 0;
        addr.format = 0;
    } else {
        loopStart = start + SAMPLES_TO_NIBBLES(split->loopStart);
        end = start + SAMPLES_TO_NIBBLES(split->loopStart + loopLength);
        addr.loopFlag = 1;
        addr.format = 0;
        loop.loop_pred_scale = info->loopPredScale;
        loop.loop_yn1 = info->loopYn1;
        loop.loop_yn2 = info->loopYn2;
        AXSetVoiceAdpcmLoop(self->voice, &loop);
    }
    addr.loopAddressHi = loopStart >> 16;
    addr.loopAddressLo = loopStart;
    addr.endAddressHi = end >> 16;
    addr.endAddressLo = end;
    addr.currentAddressHi = start >> 16;
    addr.currentAddressLo = start;

    adpcm.a[0][0] = info->coef[0][0];
    adpcm.a[1][0] = info->coef[1][0];
    adpcm.a[2][0] = info->coef[2][0];
    adpcm.a[3][0] = info->coef[3][0];
    adpcm.a[4][0] = info->coef[4][0];
    adpcm.a[5][0] = info->coef[5][0];
    adpcm.a[6][0] = info->coef[6][0];
    adpcm.a[7][0] = info->coef[7][0];
    adpcm.a[0][1] = info->coef[0][1];
    adpcm.a[1][1] = info->coef[1][1];
    adpcm.a[2][1] = info->coef[2][1];
    adpcm.a[3][1] = info->coef[3][1];
    adpcm.a[4][1] = info->coef[4][1];
    adpcm.a[5][1] = info->coef[5][1];
    adpcm.a[6][1] = info->coef[6][1];
    adpcm.a[7][1] = info->coef[7][1];
    adpcm.gain = info->gain;
    adpcm.pred_scale = info->predScale;
    adpcm.yn1 = info->yn1;
    adpcm.yn2 = info->yn2;

    rate = self->rate * (f32)__ieee754_pow(2.0, self->pitch / 1200.0) / 32000.0f;
    ratio = rate * 65536.0;
    if (ratio > 0x40000) {
        OSReport("SND Sample Rate Over.\n");
        OSReport("BLK_NO : %d / REQ_NO : %d\n", request->block, request->request);
        ratio = 0x40000;
    }
    src.ratioHi = ratio >> 16;
    src.ratioLo = ratio;
    src.currentAddressFrac = 0;
    src.last_samples[0] = 0;
    src.last_samples[1] = 0;
    src.last_samples[2] = 0;
    src.last_samples[3] = 0;
    AXSetVoiceAddr(self->voice, &addr);
    AXSetVoiceAdpcm(self->voice, &adpcm);
    AXSetVoiceSrc(self->voice, &src);
    AXSetVoiceSrcType(self->voice, 1);
}
