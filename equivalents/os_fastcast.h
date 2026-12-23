/*
 * READABLE EQUIVALENT, NOT PART OF THE MATCHING BUILD. See README.md in this folder.
 *
 * The two SDK helpers of include/os_fastcast.h in plain C, for a port: put this folder ahead of include/ there.
 * Used by fn_801AA158.
 */
#ifndef OS_FASTCAST_H
#define OS_FASTCAST_H

/* The original sets CPU registers up for the conversions; plain C needs no setup. */
static inline void OSInitFastCast(void) {
}

/* Stores *in as a u8: limited to 0-255, fraction cut off. A plain (u8) cast is not the same: 256.0f must give 255. */
static inline void OSf32tou8(float* in, volatile unsigned char* out) {
    float value = *in;
    *out = value < 0.0f ? 0 : value > 255.0f ? 255 : (unsigned char)value;
}

#endif
