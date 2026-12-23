/* Sets speed5C to 3.0 and an animation mode on the seven pieces each of lbl_802D939C, the object's
 * parts and lbl_802D9380; the sixth and seventh get their own modes. Then creates three pieces with
 * fn_800C5228 for the lbl_802D93B8 row six before the object's selection.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0x14];
    u8 mode;
} Anim;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x5C];
    f32 speed5C;
    u8 pad60[0x98 - 0x60];
    f32 scale98;
    u8 pad9C[0xA8 - 0x9C];
    f32 red, green, blue;
    u8 padB4[0xCC - 0xB4];
    u8 selection, valueCD;
    u8 padCE[2];
    u32 flags;
    u8 padD4[0x114 - 0xD4];
    Anim anim114;
    u8 pad129[0x158 - 0x129];
    Obj *parts[32];
    u8 pad1D8[0x226 - 0x1D8];
    u16 value226;
};

typedef struct {
    u8 type, value1;
    u16 value2, id, value6, value8, valueA, valueC, valueE;
} Item;

extern Item lbl_802D93B8[];
extern Obj *lbl_802D9380[], *lbl_802D939C[];

extern Obj *fn_800C5228(s32, s32, Vec *, s32);

void fn_8011EC30(Obj *self) {
    Vec pos;
    Obj *piece;
    Anim *anim;
    s32 i;
    s32 row;
    u32 y;

    for (i = 0; i < 7; i++) {
        piece = lbl_802D939C[i];
        if (piece) {
            anim = &piece->anim114;
            if (i == 5) {
                anim->mode = 8;
            } else if (i == 6) {
                anim->mode = 6;
            } else {
                anim->mode = 5;
            }
            piece->speed5C = 3.0f;
        }
        piece = self->parts[i + 5];
        if (piece) {
            anim = &piece->anim114;
            if (i == 5) {
                anim->mode = 8;
            } else if (i == 6) {
                anim->mode = 6;
            } else {
                anim->mode = 5;
            }
            piece->speed5C = 3.0f;
        }
        piece = lbl_802D9380[i];
        if (piece) {
            anim = &piece->anim114;
            piece->speed5C = 3.0f;
            piece->red = piece->green = piece->blue = 72.0f;
            piece->scale98 = 0.7f;
            if (i == 5) {
                piece->red = piece->green = piece->blue = 255.0f;
                anim->mode = 9;
                piece->value226--;
            } else if (i == 6) {
                anim->mode = 7;
                piece->scale98 = 1.0f;
            } else {
                anim->mode = 5;
            }
        }
    }

    row = self->selection - 6;
    y = 49;
    pos.z = 0.0f;
    pos.x = 162.0f;
    pos.y = y;
    piece = fn_800C5228(lbl_802D93B8[row].valueC, 0x32, &pos, 17);
    if (piece) {
        piece->flags |= 0x2000;
        piece->speed5C = 3.0f;
        piece->anim114.mode = 5;
    }
    pos.x = 96.0f;
    pos.y = y;
    piece = fn_800C5228(lbl_802D93B8[row].id, 0x32, &pos, 18);
    if (piece) {
        piece->flags |= 0x2000;
        piece->red = piece->green = piece->blue = 72.0f;
        piece->speed5C = 3.0f;
        piece->anim114.mode = 5;
    }
    pos.x = 60.0f;
    pos.y = y;
    piece = fn_800C5228(lbl_802D93B8[row].value2, 0x32, &pos, 15);
    if (piece) {
        piece->anim114.mode = 5;
        piece->flags |= 0x2000;
        piece->speed5C = 3.0f;
        piece->red = piece->green = piece->blue = 72.0f;
        piece->scale98 = 0.7f;
    }
}
