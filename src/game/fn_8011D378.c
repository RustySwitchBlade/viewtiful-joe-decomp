/* Selection step of the item table. State 0 reads the input words: it sets the selection to 0xFF
 * (saving it in valueCD), restores it from valueCD, calls fn_8011F920 for the selected item, or moves
 * the selection up or down by one; the previous selection is kept in valueCE. State 1 waits until the
 * colours of that row's piece (parts[3] if valueCE is 0xFF) are at most 72, then returns to state 0.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x90];
    u8 state90, state91, state92, state93;
    u8 pad94[0xA8 - 0x94];
    f32 red, green, blue;
    u8 padB4[0xC4 - 0xB4];
    f32 valueC4;
    u8 padC8[4];
    u8 selection, valueCD, valueCE, padCF;
    u32 flags;
    u8 padD4[0x10B - 0xD4];
    u8 order;
    s32 value10C;
    u8 pad110[0x128 - 0x110];
    u8 mode128;
    u8 pad129[0x158 - 0x129];
    Obj *parts[32];
};

typedef struct {
    u8 type, value1;
    u16 value2, id, value6, value8, valueA, valueC, valueE;
} Item;

typedef struct {
    u8 pad0[0x18];
    u32 pressed;
    u8 pad1C[4];
    u32 repeat;
} Input;

extern Input lbl_8026E940;
extern Item lbl_802D93B8[];

extern Obj *fn_800C5228(s32, s32, Vec *, s32);
extern void fn_8011E47C(Obj *);
extern void fn_8011E9C8(Obj *);
extern void fn_8011EC30(Obj *);
extern void fn_8011EF08(Obj *);
extern void fn_8011F308(Obj *, s32);
extern s32 fn_8011F920(Obj *, s32);
extern s32 fn_80129D10(s32, s32);
extern void fn_8019CAC0(Obj *);

void fn_8011D378(Obj *self) {
    Vec pos;
    Obj *piece;
    s32 result;
    Input *input = &lbl_8026E940;

    pos.z = 0.0f;
    switch (self->state92) {
    case 0:
        if ((input->pressed & 0x11201) && self->selection != 0xFF) goto deselect;
        if ((input->pressed & 0x20002) && self->selection == 0xFF) goto reselect;
        if (input->pressed & 0x100) {
            self->state92 = 0;
            self->state93 = 0;
            if (self->selection == 0xFF) {
                fn_80129D10(1, 9);
                self->state90 = 2;
                self->state91 = 0;
                break;
            }
            result = fn_8011F920(self, self->selection);
            if (result == 3) break;
            piece = self->parts[4];
            if (piece) {
                piece->order = 0;
                piece->red = piece->green = piece->blue = 168.0f;
            }
            if (result == 1) {
                fn_80129D10(1, 4);
                self->state91 = 1;
                self->state92 = 5;
            } else if (result == 2) {
                fn_80129D10(1, 4);
                self->state91 = 1;
                self->state92 = 6;
            } else {
                fn_80129D10(1, 2);
                self->state90 = 1;
                self->state91 = 1;
            }
        } else if ((input->repeat & 0x40004) && self->selection != 0xFF) {
            if (lbl_802D93B8[self->selection + 1].id != 0xFFFF) {
                fn_80129D10(1, 0);
                self->valueCE = self->selection;
                self->selection++;
                if (self->selection <= 6) {
                    fn_8011E47C(self);
                    fn_8011F308(self, 0);
                } else {
                    fn_8011E9C8(self);
                    fn_8011F308(self, 1);
                }
                self->state92++;
            } else {
deselect:
                fn_80129D10(1, 1);
                self->valueCE = self->selection;
                self->valueCD = self->selection;
                self->selection = 0xFF;
                fn_8011E47C(self);
                piece = self->parts[4];
                if (piece) {
                    piece->value10C = 0x1040100;
                    piece->valueC4 = 0.88f;
                }
                pos.x = 73.0f;
                pos.y = 292.0f;
                self->parts[4] = fn_800C5228(0x32, 0x32, &pos, 12);
                piece = self->parts[3];
                if (piece) fn_8019CAC0(piece);
                pos.x = 48.0f;
                pos.y = 293.0f;
                piece = fn_800C5228(0x34, 0x32, &pos, 11);
                if (piece) {
                    piece->mode128 = 2;
                    piece->red = piece->green = piece->blue = 72.0f;
                }
                self->parts[3] = piece;
                self->state92++;
            }
        } else if ((input->repeat & 0x80008) && self->selection != 0) {
            if (self->selection == 0xFF) {
reselect:
                fn_80129D10(1, 0);
                self->valueCE = self->selection;
                self->selection = self->valueCD;
                fn_8011E47C(self);
                fn_8011F308(self, 0);
                piece = self->parts[3];
                if (piece) fn_8019CAC0(piece);
                pos.x = 48.0f;
                pos.y = 293.0f;
                piece = fn_800C5228(0x34, 0x32, &pos, 11);
                if (piece) {
                    piece->mode128 = 4;
                    piece->flags |= 0x2000;
                    piece->red = piece->green = piece->blue = 255.0f;
                }
                self->parts[3] = piece;
                self->state92++;
            } else if (self->selection != 0) { /* always true here; the original tests it again */
                fn_80129D10(1, 0);
                self->valueCE = self->selection;
                self->selection--;
                if (self->selection <= 5) {
                    fn_8011E47C(self);
                    fn_8011F308(self, 0);
                } else {
                    fn_8011EC30(self);
                    fn_8011F308(self, 2);
                }
                self->state92++;
            }
        }
        break;
    case 1:
        if (self->valueCE != 0xFF) {
            u32 n = self->valueCE;
            if (n > 6) n = 6;
            piece = self->parts[n + 5];
            if (piece && piece->red <= 72.0f && piece->green <= 72.0f && piece->blue <= 72.0f) {
                fn_8011EF08(self);
                self->state92 = 0;
                self->state93 = 0;
            }
        } else {
            piece = self->parts[3];
            if (piece && piece->red <= 72.0f && piece->green <= 72.0f && piece->blue <= 72.0f) {
                self->state92 = 0;
                self->state93 = 0;
            }
        }
        break;
    }
}
