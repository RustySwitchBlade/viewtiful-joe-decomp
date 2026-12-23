#include "game.h"
#include "game_entity.h"

void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);
void fn_800DD9A0(GameEntity *, const void *);
extern u8 lbl_8021D940[];
extern u8 lbl_8021D978[];

/* The fields of GameEntity this function uses that have no name in game_entity.h */
typedef struct {
    u8 pad0[0x1AC];
    f32 angle1AC;
    u8 pad1B0[0x254 - 0x1B0];
    void *matrix254;
} EntityFields;

#define FIELDS(entity) ((EntityFields *)(entity))

/* Four steps on state92. Step 1 creates an entity at this one's transformed position each time valueA4 passes 1, until
   the link's mode9B4 has its lowest bit clear; step 2 counts alpha277 down to 0; step 3 sets flags7A8's top bit. */
void fn_800A4640(GameEntity *e) {
    GameVec3 position;
    GameEntity *child;

    e->valueA4 += lbl_803381B0->value52484;
    e->flags8C |= 4;

    switch (e->state92) {
    case 0:
        e->flags8C &= ~0x10;
        e->alpha277 = 0xFF;
        fn_80129E1C(e, 1, 0);
        e->state92++;
        /* fall through */
    case 1:
        if (e->valueA4 > 1.0f) {
            PSMTXMultVec(FIELDS(e)->matrix254, &e->transform.position, &position);
            child = fn_8009F4E8(-1, 0x6B703, 0xA0, 8, 0xFF, 0x202, FIELDS(e->link106C)->angle1AC,
                                position.x, position.y, position.z, 0xFF, 0);
            if (child != NULL) {
                child->link106C = e;
            }
            e->valueA4 = 0.0f;
        }
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_8021D940);
            fn_800DD9A0(e, lbl_8021D978);
        }
        if ((e->link106C->mode9B4 & 1) == 0) {
            e->state92 = 2;
        }
        break;
    case 2:
        e->flags8C |= 0x10;
        if (e->alpha277 < 0x1E) {
            e->alpha277 = 0;
            e->state92++;
        } else {
            e->alpha277 -= 0x1E;
        }
        break;
    case 3:
        e->flags7A8 |= 0x80000000;
        break;
    }
}
