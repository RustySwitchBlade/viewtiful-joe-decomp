#include "game.h"

typedef struct { u32 w[8]; } TexObj;
typedef struct { u32 w[3]; } TlutObj;
typedef f32 Matrix[3][4];

typedef struct TexHeader { u8 pad0[4]; u32 format; } TexHeader;

typedef struct Entry {
    TexObj obj;
    TlutObj tlut;
    Matrix mtx;
    TexHeader *header;
    void *data;
    u16 flags;
    u16 id;
} Entry;

typedef struct Tables {
    u8 pad0[0xA0];
    Entry *entries;
    u8 padA4[0x4D708 - 0xA4];
    u16 slots[0x500];
    u16 next;
} Tables;

void fn_801A8B38(s32, s32);
void fn_800EA148(Matrix);
void GXSetZMode(u8, u32, u8);
void GXSetZCompLoc(u8);
void GXSetNumTevStages(u8);
void GXSetTevOrder(u32, u32, u32, u32);
void GXSetNumTexGens(u8);
void GXLoadTlut(TlutObj *, u32);
void GXLoadTexObj(TexObj *, u32);
void GXLoadTexMtxImm(Matrix, u32, u32);
void GXSetTexCoordGen2(u32, u32, u32, u32, u8, u32);

Entry *fn_800C418C(s32 index)
{
    Tables *t = (Tables *)lbl_803381B0;
    Entry *entries = t->entries;
    u32 slot = t->slots[index];
    Entry *e;

    if (slot > 0x4FF || (e = (Entry *)(slot * sizeof(Entry) + (u32)entries))->data == 0) {
        return 0;
    }
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(0);
    GXSetNumTevStages(1);
    fn_801A8B38(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetNumTexGens(1);
    if (e->header->format - 8 <= 1) {
        GXLoadTlut(&e->tlut, 0);
    }
    GXLoadTexObj(&e->obj, 0);
    fn_800EA148(e->mtx);
    GXLoadTexMtxImm(e->mtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    return e;
}
