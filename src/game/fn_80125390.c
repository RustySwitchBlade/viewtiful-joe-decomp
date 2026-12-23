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

typedef struct StreamHeader {
    u8 pad0[0x20];
    u16 coef[2][16];
    u16 gain[2];
    u16 predScale[2];
    u16 yn1[2];
    u16 yn2[2];
} StreamHeader;

typedef struct Stream {
    u8 pad0[0xC];
    StreamHeader *header;
    u8 pad10[0xC];
    u32 flags;
    u8 pad20[7];
    u8 mode;
    u8 pad28[8];
    f32 rate;
    u8 pad34[0x70];
    u32 current[2];
    u32 loop[2];
    u32 end[2];
    u8 padBC[0xC];
    void *voice[2];
} Stream;

void AXSetVoiceType(void *voice, u16 type);
void AXSetVoiceAddr(void *voice, AXPBADDR *addr);
void AXSetVoiceAdpcm(void *voice, AXPBADPCM *adpcm);
void AXSetVoiceSrc(void *voice, AXPBSRC *src);
void AXSetVoiceSrcType(void *voice, u32 type);

/* Sets the type, addresses, ADPCM coefficients and resampling ratio of a stream's one or two AX voices. */
void fn_80125390(Stream *stream)
{
    AXPBADDR addr;
    AXPBSRC src;
    AXPBADPCM adpcm;
    StreamHeader *header;
    u32 ratio;
    u32 srcType;
    s32 looped;
    s32 i;

    header = stream->header;
    ratio = stream->rate / 32000.0f * 65536.0f;
    srcType = stream->rate != 32000.0f;
    looped = 1;
    if (stream->mode & 4) {
        looped = 0;
    }

    src.ratioHi = ratio >> 16;
    src.ratioLo = ratio;
    src.currentAddressFrac = 0;
    src.last_samples[0] = 0;
    src.last_samples[1] = 0;
    src.last_samples[2] = 0;
    src.last_samples[3] = 0;
    addr.loopFlag = looped;
    addr.format = 0;
    addr.loopAddressHi = stream->loop[0] >> 16;
    addr.loopAddressLo = stream->loop[0];
    addr.endAddressHi = stream->end[0] >> 16;
    addr.endAddressLo = stream->end[0];
    addr.currentAddressHi = stream->current[0] >> 16;
    addr.currentAddressLo = stream->current[0];
    for (i = 0; i < 8; i++) {
        adpcm.a[i][0] = header->coef[0][i];
        adpcm.a[i][1] = header->coef[0][i + 8];
    }
    adpcm.gain = header->gain[0];
    adpcm.pred_scale = header->predScale[0];
    adpcm.yn1 = header->yn1[0];
    adpcm.yn2 = header->yn2[0];
    if (looped == 1) {
        AXSetVoiceType(stream->voice[0], 1);
    } else {
        AXSetVoiceType(stream->voice[0], 0);
    }
    AXSetVoiceAddr(stream->voice[0], &addr);
    AXSetVoiceAdpcm(stream->voice[0], &adpcm);
    AXSetVoiceSrc(stream->voice[0], &src);
    AXSetVoiceSrcType(stream->voice[0], srcType);

    if (!(stream->flags & 2)) {
        addr.loopFlag = looped;
        addr.format = 0;
        addr.loopAddressHi = stream->loop[1] >> 16;
        addr.loopAddressLo = stream->loop[1];
        addr.endAddressHi = stream->end[1] >> 16;
        addr.endAddressLo = stream->end[1];
        addr.currentAddressHi = stream->current[1] >> 16;
        addr.currentAddressLo = stream->current[1];
        for (i = 0; i < 8; i++) {
            adpcm.a[i][0] = header->coef[1][i];
            adpcm.a[i][1] = header->coef[1][i + 8];
        }
        adpcm.gain = header->gain[1];
        adpcm.pred_scale = header->predScale[1];
        adpcm.yn1 = header->yn1[1];
        adpcm.yn2 = header->yn2[1];
        if (looped == 1) {
            AXSetVoiceType(stream->voice[1], 1);
        } else {
            AXSetVoiceType(stream->voice[1], 0);
        }
        AXSetVoiceAddr(stream->voice[1], &addr);
        AXSetVoiceAdpcm(stream->voice[1], &adpcm);
        AXSetVoiceSrc(stream->voice[1], &src);
        AXSetVoiceSrcType(stream->voice[1], srcType);
    }
}
