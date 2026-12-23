#include "movie.h"

void* fn_800E842C(MovieHandle* handle, u32* length) {
    void* buffer = handle->defaultAudioBuffer;
    u32 frame;
    u32 frameCount;
    int i;
    register u32 rawFrame __asm__("r0");
    *length = handle->defaultAudioLength;
    if (!(handle->flags & 2)) return buffer;
    if (handle->flags & 4) return buffer;
    rawFrame = handle->nextAudioFrame;
    frame = rawFrame;
    frameCount = handle->frameCount;
    __asm__ volatile("" : "+r"(frame), "+r"(frameCount));
    if (rawFrame >= frameCount) return buffer;
    if (frame > handle->currentFrame + 1) return buffer;
    rawFrame = handle->transitionFrames;
    if (rawFrame != 0) return buffer;
    rawFrame = (s16)handle->audioChunks[0].frame;
    i = 0;
    if ((s32)frame != (s32)rawFrame) {
        register s32 matchingFrame __asm__("r7") = frame;
        u16* cursor = &handle->audioChunks[0].frame;
        do {
            i++;
            if (i > 2) break;
            cursor += 6;
        } while (matchingFrame != (s16)*cursor);
    }
    if (i < 3) {
        handle->nextAudioFrame = frame + 1;
        *length = handle->audioChunks[i].length;
        return handle->audioChunks[i].buffer;
    }
    if (frame < handle->currentFrame) {
        handle->nextAudioFrame = handle->currentFrame;
        for (i = 0; i < 3; i++) {
            if ((s32)handle->nextAudioFrame == (s16)handle->audioChunks[i].frame) break;
        }
        if (i < 3) {
            handle->nextAudioFrame++;
            *length = handle->audioChunks[i].length;
            return handle->audioChunks[i].buffer;
        }
        return buffer;
    }
    return buffer;
}
