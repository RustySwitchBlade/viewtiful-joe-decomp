/* Passes three ids of each row of the item table lbl_802D93B8 to fn_800C5430, up to the
 * first row whose id is 0xFFFF. Then creates three pieces with fn_800C5228 for each of seven rows and
 * stores them in lbl_802D939C, the object's parts and lbl_802D9380. The first of the seven
 * depends on the object's selection, or on valueCD when selection is 0xFF.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x98];
    f32 scale98;
    u8 pad9C[0xA8 - 0x9C];
    f32 red, green, blue;
    u8 padB4[0xC4 - 0xB4];
    f32 valueC4;
    u8 padC8[4];
    u8 selection, valueCD;
    u8 padCE[2];
    u32 flags;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x158 - 0x110];
    Obj *parts[32];
    u8 pad1D8[0x226 - 0x1D8];
    u16 value226;
};

typedef struct {
    u8 type, value1;
    u16 value2, id, value6, value8, valueA, valueC, valueE;
} Item;

typedef struct {
    u8 pad0[0xF4];
    u32 flagsF4;
} Game;

extern Game *lbl_803381B0;
extern Item lbl_802D93B8[];
extern Obj *lbl_802D9380[], *lbl_802D939C[];

extern Obj *fn_800C5228(s32, s32, Vec *, s32);
extern void fn_800C5430(u16);
extern void fn_8019CAC0(Obj *);
void fn_8011F3CC(Obj *, s32, u32);

void fn_8011EF08(Obj *self) {
    Vec pos;
    Obj *piece;
    u32 i, n;
    u32 row = 0;

    for (i = 0; lbl_802D93B8[i].id != 0xFFFF; i++) {
        fn_800C5430(lbl_802D93B8[i].value2);
        fn_800C5430(lbl_802D93B8[i].id);
        fn_800C5430(lbl_802D93B8[i].valueC);
    }
    if (self->selection == 0xFF) {
        if (self->valueCD > 6) {
            row = self->valueCD - 6;
        }
        pos.z = 0.0f;
        for (i = 0; i < 7; i++) {
            pos.x = 162.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[row].valueC, 0x32, &pos, 17);
            if (piece) {
                piece->flags |= 0x2000;
            }
            lbl_802D939C[i] = piece;
            pos.x = 96.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[row].id, 0x32, &pos, 18);
            if (piece) {
                piece->flags |= 0x2000;
                piece->red = piece->green = piece->blue = 72.0f;
            }
            self->parts[i + 5] = piece;
            pos.x = 60.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[row].value2, 0x32, &pos, 16);
            if (piece) {
                piece->flags |= 0x2000;
                piece->scale98 = 0.7f;
                piece->red = piece->green = piece->blue = 72.0f;
            }
            lbl_802D9380[i] = piece;
            row++;
        }
    } else {
        if (self->selection > 6) {
            row = self->selection - 6;
        }
        pos.z = 0.0f;
        for (i = 0; i < 7; i++) {
            pos.x = 162.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[row].valueC, 0x32, &pos, 17);
            if (piece) {
                piece->flags |= 0x2000;
            }
            lbl_802D939C[i] = piece;
            pos.x = 96.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[row].id, 0x32, &pos, 18);
            if (piece) {
                piece->flags |= 0x2000;
                n = self->selection;
                if (n > 6) n = 6;
                if (n == i) {
                    piece->red = piece->green = piece->blue = 255.0f;
                } else {
                    piece->red = piece->green = piece->blue = 72.0f;
                }
            }
            self->parts[i + 5] = piece;
            pos.x = 60.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[row].value2, 0x32, &pos, 15);
            if (piece) {
                piece->flags |= 0x2000;
                n = self->selection;
                if (n > 6) n = 6;
                if (n != i) {
                    piece->value226++;
                    piece->red = piece->green = piece->blue = 72.0f;
                    piece->scale98 = 0.7f;
                }
            }
            lbl_802D9380[i] = piece;
            row++;
        }
    }
    fn_8011F3CC(self, self->selection, 0);
}

/* Marks the old piece parts[4], if there is one, and replaces it with a new one at the row of the selection
 * (rows after the seventh count as the seventh). The callers' second argument is not used. */
void fn_8011F308(Obj *self, s32 unused) {
    Vec pos;
    Obj *piece;
    u32 row;

    piece = self->parts[4];
    if (piece != NULL) {
        piece->value10C = 0x1040100;
        piece->valueC4 = 0.88f;
        piece->value226++;
    }
    row = self->selection;
    if (row > 6) row = 6;
    pos.x = 165.0f;
    pos.y = row * 30 + 76;
    pos.z = 0.0f;
    self->parts[4] = fn_800C5228(0x1C, 0x32, &pos, 0x13);
}

/* Removes the piece parts[0] and replaces it with the one for an item: one of three ids of the item's row of
 * lbl_802D93B8 (kinds 0 to 2) or a fixed id (kinds 3 to 5, and item 0xFF). For kind 0, items 6, 7 and 8 get id 0x28
 * while their bit of the game's flagsF4 is clear. */
void fn_8011F3CC(Obj *self, s32 item, u32 kind) {
    Vec pos;
    Obj *piece = self->parts[0];

    if (piece != NULL) fn_8019CAC0(piece);
    pos.x = 308.0f;
    pos.y = 367.0f;
    pos.z = 0.0f;
    if (item == 0xFF) {
        piece = fn_800C5228(0x18E, 0x32, &pos, 12);
    } else {
        switch (kind) {
        case 0:
            if (item == 6 && !(lbl_803381B0->flagsF4 & 1)) {
                piece = fn_800C5228(0x28, 0x32, &pos, 12);
            } else if (item == 7 && !(lbl_803381B0->flagsF4 & 4)) {
                piece = fn_800C5228(0x28, 0x32, &pos, 12);
            } else if (item == 8 && !(lbl_803381B0->flagsF4 & 4)) {
                piece = fn_800C5228(0x28, 0x32, &pos, 12);
            } else {
                piece = fn_800C5228(lbl_802D93B8[item].value6, 0x32, &pos, 12);
            }
            break;
        case 1:
            piece = fn_800C5228(lbl_802D93B8[item].value8, 0x32, &pos, 12);
            break;
        case 2:
            piece = fn_800C5228(lbl_802D93B8[item].valueA, 0x32, &pos, 12);
            break;
        case 3:
            piece = fn_800C5228(0x18A, 0x32, &pos, 12);
            break;
        case 4:
            piece = fn_800C5228(0x18B, 0x32, &pos, 12);
            break;
        case 5:
            piece = fn_800C5228(0x18C, 0x32, &pos, 12);
            break;
        }
    }
    if (piece != NULL) piece->flags |= 0x2000;
    self->parts[0] = piece;
}
