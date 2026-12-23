#include "game.h"

/* What fn_8000583C returns; only its first word is used here. */
typedef struct {
    u32 flags0;
} Entry;

/* The parts used here of the entity fn_801479C4 creates. */
typedef struct {
    u8 pad0[0xA4];
    f32 baseA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x780 - 0x190];
    Entry *entry780;
} StageActor;

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timer;
    u8 padA8[0xD8 - 0xA8];
    StageActor *actorD8;
} StageCtl;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x144];
    u32 flags144;
} GameFlags;

extern u8 lbl_8023E894[];
extern u8 lbl_8023E89C[];

void fn_8018D1FC(void *, s32, void *, void *, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
int fn_80129E1C(void *, int, int);
void fn_8018A744(void *, s32);

/* Four-state stage script: waits for two flags of Game, raises actorD8's y to 450 above its baseA4, counts to 30,
 * then resets state91 and advances state90. */
void fn_80147AB4(StageCtl *e)
{
    StageActor *actor = e->actorD8;

    switch (e->state91) {
    case 0:
        if ((((GameFlags *)lbl_803381B0)->flags144 & 0x10000000) && (lbl_803381B0->flagsA70 & 0x400)) {
            fn_8018D1FC(e, 1, lbl_8023E89C, lbl_8023E894, 0);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 1:
        fn_8018A344(3, 3);
        fn_8009FEC0(0xC6, 4, 6);
        fn_8009FEC0(0xCC, 4, 6);
        fn_8009FEC0(0xE5, 4, 6);
        lbl_803381B0->flagsA80 |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2350.0f, -3900.0f, 16006.0f, 0.08f, 5.65f, 860.0f);
        fn_80129E1C(actor, 0, 5);
        e->timer = 0.0f;
        e->state91++;
        break;
    case 2:
        actor->position184.y += 10.0f;
        if (actor->position184.y >= actor->baseA4 + 450.0f) {
            actor->position184.y = actor->baseA4 + 450.0f;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129E1C(actor, 2, 5);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 3:
        e->timer += 1.0f;
        if (e->timer >= 30.0f) {
            actor->entry780->flags0 &= ~2;
            lbl_803381B0->flagsA90 |= 0x10000000;
            fn_8018A744(e, 0);
            e->state90++;
            e->state91 = 0;
        }
        break;
    }
}
