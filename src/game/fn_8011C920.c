/* Fills the item table lbl_802D93B8 from lbl_80204EC8, replaces some ids according to the work
 * area's flags and levels, then creates pieces with fn_800C5228: fixed ones, and one per unit of count.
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
    u8 pad94[4];
    f32 scale98;
    u8 pad9C[0xA8 - 0x9C];
    f32 red, green, blue;
    u8 padB4[0xCC - 0xB4];
    u8 selection;
    u8 padCD;
    u8 valueCE;
    u8 padCF;
    u32 flags;
    u8 padD4[0x10B - 0xD4];
    u8 order;
    u8 pad10C[0x158 - 0x10C];
    Obj *parts[32];
};

typedef struct {
    u8 type, value1;
    u16 value2, id, value6, value8, valueA, valueC, valueE;
} Item;

typedef struct {
    u16 value2, id, value6, value8, valueA, valueC;
} ItemRow;

typedef struct {
    u8 pad0[0xE4];
    s16 valueE4, count;
    u8 padE8[6];
    u8 levelEE, levelEF, modeF0, padF1;
    u16 countF2;
    u32 flagsF4;
    u8 padF8[0x5245E - 0xF8];
    s16 red, green, blue;
} Work;

typedef struct {
    u8 pad[0xFB8];
    Obj *parts[32];
    u8 pad1038[0x2904 - 0x1038];
    s32 value2904;
} Player;

extern Work *lbl_803381B0;
extern Player lbl_802C6280;
extern Item lbl_802D93B8[];
extern const ItemRow lbl_80204EC8[];

Obj *fn_800C5228(s32, s32, Vec *, s32);
void fn_8011E47C(Obj *);
void fn_8011F308(Obj *, s32);
void fn_8011F3CC(Obj *, s32, s32);
void fn_8011F584(Player *);
void fn_8011F7FC(Player *);
void fn_8019CAC0(Obj *);

/* Byte tables of fn_8011FADC. They come before this function's constants in the original. */
const u8 lbl_80204F88[] __attribute__((section(".rodata"))) = {3, 5, 10, 15, 20, 30, 50, 100, 150, 200};
const u8 lbl_80204F94[] __attribute__((section(".rodata"))) = {10, 30, 50, 100, 200};

#define W lbl_803381B0

/* The two selectors write the sum back to their argument: it keeps the original's register use. */
static inline void setItem10Id(u16 level) {
    if ((u8)level != 0) {
        if ((u8)level == 7) lbl_802D93B8[10].id = 0x19D;
        else if ((u8)level == 8) lbl_802D93B8[10].id = 0x2F;
        else if ((u8)level == 9) lbl_802D93B8[10].id = 0x30;
        else {
            level = (u8)level + 0x196;
            lbl_802D93B8[10].id = level;
        }
    } else lbl_802D93B8[10].id = 0x16;
}

static inline void setItem12Id(u16 level) {
    if ((u8)level != 0) {
        if ((u8)level > 3) lbl_802D93B8[12].id = 0x1A1;
        else {
            level = (u8)level + 0x19D;
            lbl_802D93B8[12].id = level;
        }
    } else lbl_802D93B8[12].id = 0x3F;
}

void fn_8011C920(Obj *self) {
    Vec pos;
    Obj *piece;
    u32 i;
    Player *player = &lbl_802C6280;

    for (i = 0; i < 16; i++) {
        lbl_802D93B8[i].type = 0xFF;
        lbl_802D93B8[i].value1 = 0;
        lbl_802D93B8[i].value2 = 0xFFFF;
        lbl_802D93B8[i].id = 0xFFFF;
        lbl_802D93B8[i].value6 = 0xFFFF;
        lbl_802D93B8[i].value8 = 0xFFFF;
        lbl_802D93B8[i].valueA = 0xFFFF;
        lbl_802D93B8[i].valueC = 0xFFFF;
    }
    for (i = 0; i < 13; i++) {
        lbl_802D93B8[i].type = i;
        lbl_802D93B8[i].value2 = lbl_80204EC8[i].value2;
        lbl_802D93B8[i].id = lbl_80204EC8[i].id;
        lbl_802D93B8[i].value6 = lbl_80204EC8[i].value6;
        lbl_802D93B8[i].value8 = lbl_80204EC8[i].value8;
        lbl_802D93B8[i].valueA = lbl_80204EC8[i].valueA;
        lbl_802D93B8[i].valueC = lbl_80204EC8[i].valueC;
    }
    if (W->modeF0 == 2) {
        lbl_802D93B8[6].type = 14;
        lbl_802D93B8[6].value2 = lbl_80204EC8[14].value2;
        lbl_802D93B8[6].id = 0x20;
        lbl_802D93B8[6].value6 = lbl_80204EC8[14].value6;
        lbl_802D93B8[6].value8 = lbl_80204EC8[14].value8;
        lbl_802D93B8[6].valueA = lbl_80204EC8[14].valueA;
        lbl_802D93B8[6].valueC = lbl_80204EC8[14].valueC;
    } else if (W->modeF0 == 1) {
        lbl_802D93B8[6].type = 14;
        lbl_802D93B8[6].value2 = lbl_80204EC8[14].value2;
        lbl_802D93B8[6].id = lbl_80204EC8[14].id;
        lbl_802D93B8[6].value6 = lbl_80204EC8[14].value6;
        lbl_802D93B8[6].value8 = lbl_80204EC8[14].value8;
        lbl_802D93B8[6].valueA = lbl_80204EC8[14].valueA;
        lbl_802D93B8[6].valueC = lbl_80204EC8[14].valueC;
    } else {
        lbl_802D93B8[6].type = 13;
        lbl_802D93B8[6].value2 = lbl_80204EC8[13].value2;
        lbl_802D93B8[6].id = lbl_80204EC8[13].id;
        lbl_802D93B8[6].value6 = lbl_80204EC8[13].value6;
        lbl_802D93B8[6].value8 = lbl_80204EC8[13].value8;
        lbl_802D93B8[6].valueA = lbl_80204EC8[13].valueA;
        lbl_802D93B8[6].valueC = lbl_80204EC8[13].valueC;
    }
    if (!(W->flagsF4 & 1)) lbl_802D93B8[6].id = 0x1E7;
    if (W->flagsF4 & 0x10) lbl_802D93B8[3].id = 0x1B;
    if (W->flagsF4 & 0x200) lbl_802D93B8[4].id = 0x1E;
    if (W->flagsF4 & 0x80) lbl_802D93B8[5].id = 0x1F;
    if (W->flagsF4 & 0x400) lbl_802D93B8[7].id = 0x21;
    if (W->flagsF4 & 0x800) lbl_802D93B8[8].id = 0x22;
    if (!(W->flagsF4 & 4)) {
        lbl_802D93B8[7].id = 0x1E7;
        lbl_802D93B8[8].id = 0x1E7;
    }
    if (W->flagsF4 & 0x1000) lbl_802D93B8[9].id = 0x25;
    setItem10Id(W->levelEE);
    if (W->count > 14) lbl_802D93B8[10].id = 0x26;
    if (W->flagsF4 & 0x4000) lbl_802D93B8[11].id = 0x27;
    setItem12Id(W->levelEF);

    self->valueCE = 0xFF;
    player->value2904 = -1;
    pos.z = 0.0f;
    pos.x = 38.0f;
    pos.y = 24.0f;
    piece = fn_800C5228(0xD4, 0x32, &pos, 15);
    if (piece) {
        piece->scale98 = 0.8f;
        piece->flags |= 0x2000;
    }
    for (i = 0; i < W->count; i++) {
        piece = player->parts[i + 16];
        if (piece) fn_8019CAC0(piece);
        pos.x = i * 28 + 90;
        pos.y = 24.0f;
        piece = fn_800C5228(0xD6, 0x32, &pos, 15);
        if (piece) {
            piece->flags |= 0x2000;
            if (i < W->valueE4) piece->order = 0;
        }
        player->parts[i + 16] = piece;
    }
    pos.x = 433.0f;
    pos.y = 73.0f;
    piece = fn_800C5228(0xF, 0x32, &pos, 14);
    if (piece) {
        piece->flags |= 0x2000;
        piece->red = W->red;
        piece->green = W->green;
        piece->blue = W->blue;
    }
    pos.x = 393.0f;
    pos.y = 70.0f;
    piece = fn_800C5228(0xC2, 0x32, &pos, 13);
    if (piece) {
        piece->scale98 = 0.7f;
        piece->flags |= 0x2000;
    }
    fn_8011F584(player);
    pos.x = 469.0f;
    pos.y = 300.0f;
    piece = fn_800C5228(4, 0x32, &pos, 13);
    if (piece) {
        piece->flags |= 0x2000;
        piece->red = W->red;
        piece->green = W->green;
        piece->blue = W->blue;
    }
    pos.x = 451.0f;
    pos.y = 316.0f;
    piece = fn_800C5228(0x24, 0x32, &pos, 12);
    if (piece) {
        piece->flags |= 0x2000;
        piece->scale98 = 0.75f;
    }
    fn_8011F7FC(player);
    pos.x = 256.0f;
    pos.y = 224.0f;
    piece = fn_800C5228(0x19, 0x32, &pos, 15);
    if (piece) piece->flags |= 0x2000;
    pos.x = 256.0f;
    pos.y = 224.0f;
    piece = fn_800C5228(0x1A, 0x32, &pos, 16);
    if (piece) piece->flags |= 0x2000;
    fn_8011E47C(self);
    fn_8011F308(self, 0);
    pos.x = 73.0f;
    pos.y = 292.0f;
    piece = fn_800C5228(0x33, 0x32, &pos, 10);
    if (piece) piece->flags |= 0x2000;
    pos.x = 48.0f;
    pos.y = 293.0f;
    piece = fn_800C5228(0x34, 0x32, &pos, 11);
    if (piece) {
        piece->flags |= 0x2000;
        piece->red = piece->green = piece->blue = 72.0f;
    }
    self->parts[3] = piece;
    pos.x = 33.0f;
    pos.y = 339.0f;
    piece = fn_800C5228(0x35, 0x32, &pos, 14);
    if (piece) piece->flags |= 0x2000;
    pos.x = 44.0f;
    pos.y = 363.0f;
    piece = fn_800C5228(0x36, 0x32, &pos, 13);
    if (piece) piece->flags |= 0x2000;
    pos.x = 33.0f;
    pos.y = 385.0f;
    piece = fn_800C5228(0x37, 0x32, &pos, 14);
    if (piece) piece->flags |= 0x2000;
    pos.x = 53.0f;
    pos.y = 393.0f;
    piece = fn_800C5228(0x38, 0x32, &pos, 13);
    if (piece) piece->flags |= 0x2000;
    pos.x = 34.0f;
    pos.y = 420.0f;
    piece = fn_800C5228(0x39, 0x32, &pos, 14);
    if (piece) piece->flags |= 0x2000;
    pos.x = 43.0f;
    pos.y = 425.0f;
    piece = fn_800C5228(0x3A, 0x32, &pos, 13);
    if (piece) piece->flags |= 0x2020;
    fn_8011F3CC(self, self->selection, 0);
    pos.x = 308.0f;
    pos.y = 367.0f;
    piece = fn_800C5228(0x45, 0x32, &pos, 14);
    if (piece) piece->flags |= 0x2000;
    self->state90++;
    self->state91 = 0;
    self->state92 = 0;
    self->state93 = 0;
}
