#include "game.h"

typedef struct {
    u8 pad0[0x250];
    s32 value250;
    u8 pad254[0x790 - 0x254];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    u8 pad7AC[0x1270 - 0x7AC];
} Ent9F65C;

typedef struct {
    u8 pad0[0x250];
    s32 value250;
    u8 pad254[0x790 - 0x254];
    u32 flags790;
    u8 pad794[0xA88 - 0x794];
} Obj9F65C;

typedef struct {
    u8 pad0[0x4];
    Ent9F65C *entities;
    Obj9F65C *objects;
    u8 padC[0x38 - 0xC];
    u32 entityCount;
    u32 objectCount;
} Game9F65C;

void fn_8019C7CC(Obj9F65C *);

#define G ((Game9F65C *)lbl_803381B0)

void fn_8009F65C(s32 all) {
    Ent9F65C *e;
    Obj9F65C *o;
    for (e = G->entities; e < G->entities + G->entityCount; e++) {
        if (e->value250 == 0 && (all == 0 || !(e->flags790 & 0x200))) {
            e->flags7A8 |= 0x80000000;
        }
    }
    for (o = G->objects; o < G->objects + G->objectCount; o++) {
        if (o->value250 == 0) {
            if (all != 0) {
                if (!(o->flags790 & 0x200)) {
                    fn_8019C7CC(o);
                }
            } else {
                fn_8019C7CC(o);
            }
        }
    }
}
