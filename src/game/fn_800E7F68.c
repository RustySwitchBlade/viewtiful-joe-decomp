#include "movie.h"

void DCFlushRange(void* start, u32 nBytes);
void fn_801F4828(void* ctx, void* src, void* dst);
void fn_801F4C7C(void* ctx, void* src, void* dst, void* a);
void fn_801F4CA0(void* ctx, void* src, void* dst, void* a, void* b);

typedef struct VideoState {
    u8 pad0[0x64];
    u16 currentFrame;
    u16 frame66;
    u8 pad68[0x6E - 0x68];
    u16 type;
    u8 pad70[0x76 - 0x70];
    u16 frame76;
    u8 context[0xC];
    void* buffer84;
    void* source;
    u16 width, height;
    u32 frameSize;
    u8 slot, prev, next, pad97;
    void* buffer98;
    MovieVideoFrame frames[3];
} VideoState;

int fn_800E7F68(VideoState* h) {
    s32 type = h->type;
    void* ctx = h->context;
    void* src = h->source;
    s32 slot = h->slot;
    s32 prev = h->prev;
    s32 next = h->next;
    s32 idx;
    void* out;

    if (type == 0x10 || type == 0x20) {
        idx = slot;
        if (h->frames[next].frame < h->frames[slot].frame) idx = next;
    } else {
        idx = slot;
    }
    if (h->frames[slot].frame >= h->currentFrame) return 0;

    switch (type) {
    case 0x10:
    default:
        out = h->frames[idx].buffer;
        fn_801F4828(ctx, src, out);
        break;
    case 0x20:
        out = h->frames[idx].buffer;
        fn_801F4C7C(ctx, src, out, h->frames[prev].buffer);
        break;
    case 0x30:
        out = h->frames[idx].buffer;
        fn_801F4CA0(ctx, src, out, h->frames[prev].buffer, h->frames[next].buffer);
        break;
    }
    h->frames[idx].frame = h->frame66 + h->frame76;
    DCFlushRange(out, h->frameSize);
    if (type == 0x10 || type == 0x20) {
        if (idx == slot) {
            h->slot = next;
            h->prev = slot;
            h->next = prev;
        } else {
            h->prev = next;
            h->next = prev;
        }
    }
    return 1;
}
