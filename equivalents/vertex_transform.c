/*
 * READABLE EQUIVALENT, NOT PART OF THE MATCHING BUILD. See README.md in this folder.
 *
 * What fn_801A5588 and fn_801A5590 do, in plain C. Both are hand-written assembly in the game and stay assembly in the
 * matching build. Their only caller, fn_801A6B70, sets the format once and then transforms a list of vertices.
 * The names here are descriptions; the originals are unknown.
 */
#include <math.h>

typedef float f32;
typedef short s16;
typedef signed int s32;
typedef unsigned int u32;

/* The original keeps this in the CPU register GQR6. */
static s32 sLoadShift;
static s32 sStoreShift;

static s32 shift6(u32 bits) {
    s32 n = bits & 0x3F; /* a signed 6-bit number */
    return n & 0x20 ? n - 0x40 : n;
}

/*
 * fn_801A5588: set the format of the vertices that fn_801A5590 reads and writes: how many of a coordinate's 16 bits are
 * its fraction. `format` is a GQR value: the shift for loads in bits 24-29, for stores in bits 8-13. The caller always
 * passes the same shift for both, and type 7 (s16) in the two type fields, which is the only type handled here.
 */
void setVertexFormat(u32 format) {
    sLoadShift = shift6(format >> 24);
    sStoreShift = shift6(format >> 8);
}

/* To s16 the way the CPU's quantised store does it: scaled, limited to the range, fraction cut off. */
static s16 toS16(f32 value) {
    value = ldexpf(value, sStoreShift);
    if (value < -32768.0f) {
        return -32768;
    }
    if (value > 32767.0f) {
        return 32767;
    }
    return (s16)value;
}

/*
 * fn_801A5590: out = matrix * in, for one vertex. The matrix is stored column by column: matrix[0..2] is multiplied by x,
 * [3..5] by y, [6..8] by z, and [9..11] is added. fmaf rounds once, like the original's multiply-add; written
 * without it, out[0] is simply m[0] * x + m[3] * y + m[6] * z + m[9].
 */
void transformVertex(const f32 matrix[12], const s16 in[3], s16 out[3]) {
    f32 x = ldexpf(in[0], -sLoadShift);
    f32 y = ldexpf(in[1], -sLoadShift);
    f32 z = ldexpf(in[2], -sLoadShift);
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 sum = fmaf(matrix[0 + i], x, matrix[9 + i]);
        sum = fmaf(matrix[3 + i], y, sum);
        sum = fmaf(matrix[6 + i], z, sum);
        out[i] = toS16(sum);
    }
}
