#include "game.h"

/* One offset per channel, from the start of the track to that channel's table (0: none). A table is
   one key number per part (-1: none), one more word, then the packed keys. */
typedef struct Track {
    s32 tables[3];
    u8 unkC[2];
    u8 partCount;
    u8 rotationType;
} Track;

#define KEY_NUMBER(entry) ((entry) & 0xFFFFF)

/* Unpacks the key of one part and channel at a frame into out. Channel 0 is a rotation: three angles
   brought between -pi and pi (type 3) or a quaternion (type 4). Channels 1 and 2 are three values in
   1/16ths and 1/4096ths. Returns 0 if the track has no such key. */
s32 fn_800E442C(f32 *out, Track *track, s32 part, s32 channel, s32 frame)
{
    s32 *entries = NULL;
    u8 *keys = NULL;
    s32 partCount = track->partCount;
    s32 rotationType;
    s32 entry;
    s16 *packed;

    if (part >= partCount) {
        return 0;
    }
    switch (channel) {
    case 0:
        if (track->tables[0] == 0) {
            return 0;
        }
        entries = (s32 *)((u8 *)track + track->tables[0]);
        keys = (u8 *)entries + (partCount + 1) * 4;
        break;
    case 1:
        if (track->tables[1] == 0) {
            return 0;
        }
        entries = (s32 *)((u8 *)track + track->tables[1]);
        keys = (u8 *)entries + (partCount + 1) * 4;
        break;
    case 2:
        if (track->tables[2] == 0) {
            return 0;
        }
        entries = (s32 *)((u8 *)track + track->tables[2]);
        keys = (u8 *)entries + (partCount + 1) * 4;
        break;
    }
    rotationType = track->rotationType;
    entry = entries[part];
    if (entry != -1) {
        switch (channel) {
        case 0:
            switch (rotationType) {
            case 3:
                packed = (s16 *)(keys + KEY_NUMBER(entry) * 6);
                packed += frame * 3;
                out[0] = *packed++;
                out[1] = *packed++;
                out[2] = *packed;
                out[0] *= 3.1415927f / 32768.0f;
                out[1] *= 3.1415927f / 32768.0f;
                out[2] *= 3.1415927f / 32768.0f;
                while (out[0] >= 3.1415927f) {
                    out[0] -= 6.2831855f;
                }
                while (out[0] <= -3.1415927f) {
                    out[0] += 6.2831855f;
                }
                while (out[1] >= 3.1415927f) {
                    out[1] -= 6.2831855f;
                }
                while (out[1] <= -3.1415927f) {
                    out[1] += 6.2831855f;
                }
                while (out[2] >= 3.1415927f) {
                    out[2] -= 6.2831855f;
                }
                while (out[2] <= -3.1415927f) {
                    out[2] += 6.2831855f;
                }
                break;
            case 4: {
                f32 *dst = out;

                packed = (s16 *)(keys + KEY_NUMBER(entry) * 8);
                packed += frame * 4;
                *dst++ = *packed++ / 32700.0f;
                *dst++ = *packed++ / 32700.0f;
                *dst++ = *packed++ / 32700.0f;
                *dst = *(u16 *)packed / 65500.0f;
                break;
            }
            default:
                return 0;
            }
            break;
        case 1: {
            s32 *words = (s32 *)(keys + KEY_NUMBER(entry) * 12);

            words += frame * 3;
            out[0] = *words++;
            out[1] = *words++;
            out[2] = *words;
            out[0] *= 0.0625f;
            out[1] *= 0.0625f;
            out[2] *= 0.0625f;
            break;
        }
        case 2:
            packed = (s16 *)(keys + KEY_NUMBER(entry) * 6);
            packed += frame * 3;
            out[0] = *packed++;
            out[1] = *packed++;
            out[2] = *packed;
            out[0] *= 1.0f / 4096.0f;
            out[1] *= 1.0f / 4096.0f;
            out[2] *= 1.0f / 4096.0f;
            break;
        }
    } else {
        return 0;
    }
    return 1;
}
