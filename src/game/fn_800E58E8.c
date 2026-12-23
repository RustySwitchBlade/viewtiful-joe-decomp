#include "movie.h"

extern MovieWork lbl_802C6050;
void* fn_800E8398(MovieHandle* handle);
void DCFlushRangeNoSync(void* start, u32 nBytes);
typedef void (*AudioCallback)(void);
void AISetDSPSampleRate(u32 rate);
void OSReport(const char* format, ...);
void OSPanic(const char* file, int line, const char* format, ...);
AudioCallback AIRegisterDMACallback(AudioCallback callback);
void fn_800E5DC4(void);

/* Eight luma samples of one line, placed as Y0 and Y1 of four YUYV words. */
#define LOAD_LUMA(line) \
    word0 = line[0]; \
    word1 = line[2]; \
    word2 = line[4]; \
    word3 = line[6]; \
    word0 <<= 24; \
    word1 <<= 24; \
    word2 <<= 24; \
    word3 <<= 24; \
    word0 |= line[1] << 8; \
    word1 |= line[3] << 8; \
    word2 |= line[5] << 8; \
    word3 |= line[7] << 8

#define ADD_CHROMA() \
    word0 |= chroma0; \
    word1 |= chroma1; \
    word2 |= chroma2; \
    word3 |= chroma3

#define STORE_WORDS(offset) \
    out[(offset)] = word0; \
    out[(offset) + 1] = word1; \
    out[(offset) + 2] = word2; \
    out[(offset) + 3] = word3

/* Copies the slot's current planar YUV frame into a YUYV buffer without scaling the samples, repeating lines
   to reach the scaled height. A negative position centres the frame. */
int fn_800E58E8(MovieSlot* slot, void* buffer) {
    u32 width, height, frameWidth, stride;
    u32 scaledHeight;
    u8* line0;
    u8* line1;
    u8* uPixels;
    u8* vPixels;
    u32* row = buffer;
    u32* out;
    u32* end;
    u32 word0, word1, word2, word3;
    u32 chroma0, chroma1, chroma2, chroma3;
    int value; /* the frame's x, then its y, then whether the current line is repeated */
    int outLine, sourceLine;
    int lines;

    if (slot->handle == NULL) {
        return 0;
    }
    line1 = fn_800E8398(slot->handle);
    if (line1 == NULL) {
        return 0;
    }
    width = fn_800E841C(slot->handle);
    height = fn_800E8424(slot->handle);
    frameWidth = lbl_80337674->width;
    stride = frameWidth >> 1;
    value = slot->unkC;
    if (value < 0) {
        value = (frameWidth - width) >> 1;
    }
    row = (u32*)((u16*)row + value);
    value = slot->unkE;
    if (value < 0) {
        value = ((f32)(int)lbl_80337674->height - (f32)height * lbl_802C6050.verticalScale) * 0.5f;
    }
    row = (u32*)((u16*)row + value * frameWidth);
    scaledHeight = (int)((f32)height * lbl_802C6050.verticalScale);
    uPixels = line1 + width * height;
    vPixels = uPixels + (width >> 1) * (height >> 1);
    outLine = 0;
    sourceLine = 0;
    for (lines = height >> 1; lines > 0; lines--) {
        outLine += 2;
        sourceLine += 2;
        if (outLine * height < sourceLine * scaledHeight) {
            outLine++;
            value = 1;
        } else {
            value = 0;
        }
        line0 = line1;
        line1 += width;
        out = row;
        end = row + (width >> 1);
        do {
            LOAD_LUMA(line0);
            chroma0 = (uPixels[0] << 16) | vPixels[0];
            chroma1 = (uPixels[1] << 16) | vPixels[1];
            chroma2 = (uPixels[2] << 16) | vPixels[2];
            chroma3 = (uPixels[3] << 16) | vPixels[3];
            ADD_CHROMA();
            STORE_WORDS(0);
            LOAD_LUMA(line1);
            ADD_CHROMA();
            STORE_WORDS(stride);
            if (value) {
                STORE_WORDS(frameWidth);
            }
            out += 4;
            uPixels += 4;
            vPixels += 4;
            line0 += 8;
            line1 += 8;
        } while (out < end);
        if (value) {
            DCFlushRangeNoSync(row, width << 1);
            DCFlushRangeNoSync(row + stride, width << 1);
            DCFlushRangeNoSync(row + frameWidth, width << 1);
            row += stride * 3;
        } else {
            DCFlushRangeNoSync(row, width << 1);
            DCFlushRangeNoSync(row + stride, width << 1);
            row += stride * 2;
        }
    }
    return 1;
}

void fn_800E5CC8(MovieSlot* slot) {
    u32 rate;
    if (slot == lbl_80337674->slots) {
        rate = fn_800E8564(slot->handle);
        switch (rate) {
        case 48042:
        case 48043:
            AISetDSPSampleRate(1);
            break;
        case 32028:
            AISetDSPSampleRate(0);
            break;
        case 0:
            OSReport("no sound data !\n");
            return;
        default:
            OSPanic("D:/NGC/redhot/prog/movie.c", 0x349, "unknown audio samples!\n");
            return;
        }
        if (rate) {
            slot->audioBuffer = 0;
            slot->previousAudioCallback = AIRegisterDMACallback(fn_800E5DC4);
            slot->flags |= 2;
            fn_800E5DC4();
        }
    }
}

/* Two strings that no function loads. They follow fn_800E5CC8's strings in the original. */
const char lbl_80201FA4[] __attribute__((section(".rodata"))) = "%s";
const char lbl_80201FA8[] __attribute__((section(".rodata"))) = ">>";
