/* Draws a string as a row of pieces: looks each character's glyph up with fn_8011B87C and creates its
 * piece with fn_800C5228. x is moved on by each glyph's width; a space only moves it by 30 times the scale.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0x40];
    f32 x40;
    u8 pad44[0x98 - 0x44];
    f32 scale98;
} Piece;

typedef struct {
    s8 character;
    u8 pad1;
    u16 id;
    s16 left;
    s16 right;
} Glyph;

/* A text label: the pieces this function creates. */
typedef struct {
    Piece *parts[15];
} Label;

u32 strlen(const char *);
Glyph *fn_8011B87C(s32);
Piece *fn_800C5228(s32, s32, Vec *, u16);

void fn_8011B688(const char *text, s32 x, s32 y, s32 kind, f32 scale, Label *label) {
    Vec pos;
    Piece *piece;
    Glyph *glyph;
    s32 i;
    s32 length;
    s32 c;
    f32 size;

    i = 0;
    length = strlen(text);
    for (; i < length; i++) {
        c = text[i];
        size = scale;
        pos.x = x;
        pos.y = y;
        pos.z = 0.0f;
        if (c == ' ') {
            x = x + scale * 30.0f;
        } else {
            glyph = fn_8011B87C(c);
            if (glyph != NULL) {
                if (c == '#') size = scale * 1.5f;
                piece = fn_800C5228(glyph->id, 0, &pos, kind);
                if (piece != NULL) {
                    piece->scale98 = size;
                    piece->x40 -= glyph->left * scale;
                    x = x + (92 - (glyph->left + glyph->right)) * scale;
                    if (label != NULL) label->parts[i] = piece;
                }
            }
        }
    }
}
