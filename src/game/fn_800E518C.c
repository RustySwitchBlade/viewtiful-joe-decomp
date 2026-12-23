#include "movie.h"

extern MovieWork lbl_802C6050;
void* fn_800E8398(MovieHandle* handle);
void DCFlushRangeNoSync(void* start, u32 nBytes);

/* Two pixels as Y0 U Y1 V. As in the original, a V below 16 sets U to 16 and leaves V as it is. */
#define CONVERT_PAIR(word, luma, i) \
    { \
        int y0, u, y1, v; \
        y0 = (((luma[(i) * 2] - 16) * scale) >> 8) + 16; \
        if (y0 < 16) y0 = 16; \
        u = (((uPixels[i] - 128) * scale) >> 8) + 128; \
        if (u < 16) u = 16; \
        y1 = (((luma[(i) * 2 + 1] - 16) * scale) >> 8) + 16; \
        if (y1 < 16) y1 = 16; \
        v = (((vPixels[i] - 128) * scale) >> 8) + 128; \
        if (v < 16) u = 16; \
        word = (y0 << 24) | (u << 16) | (y1 << 8) | v; \
    }

/* Copies the slot's current planar YUV frame into a YUYV buffer, scaling each sample by slot->scale and
   repeating lines to reach the scaled height. A negative position centres the frame. */
int fn_800E518C(MovieSlot* slot, void* buffer) {
    MovieHandle* handle = slot->handle;
    u8* frame;
    u8* line0;
    u8* line1;
    u8* uPixels;
    u8* vPixels;
    u32* row;
    u32* out;
    u32* end;
    u32 width, height, frameWidth, stride;
    u32 scaledHeight;
    u32 word0, word1, word2, word3;
    int left, top;
    int lines;
    int scale;
    int outLine, sourceLine;
    int repeatLine;

    if (handle == NULL) {
        return 0;
    }
    frame = fn_800E8398(handle);
    if (frame == NULL) {
        return 0;
    }
    width = fn_800E841C(handle);
    height = fn_800E8424(handle);
    left = slot->unkC;
    top = slot->unkE;
    frameWidth = lbl_80337674->width;
    stride = frameWidth >> 1;
    if (left < 0) {
        left = (frameWidth - width) >> 1;
    }
    if (top < 0) {
        top = ((f32)(int)lbl_80337674->height - (f32)height * lbl_802C6050.verticalScale) * 0.5f;
    }
    row = (u32*)((u16*)buffer + left);
    row = (u32*)((u16*)row + top * frameWidth);
    scaledHeight = (int)((f32)height * lbl_802C6050.verticalScale);
    line1 = frame;
    uPixels = frame + width * height;
    vPixels = uPixels + (width >> 1) * (height >> 1);
    scale = slot->scale;
    outLine = 0;
    sourceLine = 0;
    for (lines = height >> 1; lines > 0; lines--) {
        outLine += 2;
        sourceLine += 2;
        if (outLine * height < sourceLine * scaledHeight) {
            outLine++;
            repeatLine = 1;
        } else {
            repeatLine = 0;
        }
        line0 = line1;
        line1 += width;
        end = row + (width >> 1);
        for (out = row; out < end; out += 4) {
            CONVERT_PAIR(word0, line0, 0)
            CONVERT_PAIR(word1, line0, 1)
            CONVERT_PAIR(word2, line0, 2)
            CONVERT_PAIR(word3, line0, 3)
            out[0] = word0;
            out[1] = word1;
            out[2] = word2;
            out[3] = word3;
            CONVERT_PAIR(word0, line1, 0)
            CONVERT_PAIR(word1, line1, 1)
            CONVERT_PAIR(word2, line1, 2)
            CONVERT_PAIR(word3, line1, 3)
            out[stride] = word0;
            out[stride + 1] = word1;
            out[stride + 2] = word2;
            out[stride + 3] = word3;
            if (repeatLine) {
                out[stride * 2] = word0;
                out[stride * 2 + 1] = word1;
                out[stride * 2 + 2] = word2;
                out[stride * 2 + 3] = word3;
            }
            uPixels += 4;
            vPixels += 4;
            line0 += 8;
            line1 += 8;
        }
        if (repeatLine) {
            DCFlushRangeNoSync(row, width * 2);
            DCFlushRangeNoSync(row + stride, width * 2);
            DCFlushRangeNoSync(row + stride * 2, width * 2);
            row += stride * 3;
        } else {
            DCFlushRangeNoSync(row, width * 2);
            DCFlushRangeNoSync(row + stride, width * 2);
            row += stride * 2;
        }
    }
    return 1;
}
