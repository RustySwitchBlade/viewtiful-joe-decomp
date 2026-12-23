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
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timer;
    u8 padA8[0xD8 - 0xA8];
    StageActor *actorD8;
} StageCtl;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xAB4];
    u32 flagsAB4;
} GameFlags;

void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
int fn_80129E1C(void *, int, int);
void fn_8018A744(void *, s32);
void fn_8018B180(s32, s32);
s32 fn_8019CF9C(void *);

/* Three-state stage script: waits for a flag of Game, lowers actorD8's y to its baseA4, counts to 30, then calls
 * fn_8018A744 and fn_8019CF9C on itself. */
void fn_80147CC8(StageCtl *e)
{
    StageActor *actor = e->actorD8;

    switch (e->state91) {
    case 0:
        if (((GameFlags *)lbl_803381B0)->flagsAB4 & 0x40000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0xCC, 4, 6);
            fn_8009FEC0(0xE5, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2357.0f, -3960.0f, 16013.0f, 0.18f, 3.42f, 560.0f);
            fn_80129E1C(actor, 0, 5);
            e->state91++;
        }
        break;
    case 1:
        actor->position184.y -= 10.0f;
        if (actor->position184.y <= actor->baseA4) {
            actor->position184.y = actor->baseA4;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129E1C(actor, 2, 5);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        e->timer += 1.0f;
        if (e->timer >= 30.0f) {
            actor->entry780->flags0 |= 2;
            fn_8018B180(0x800, 1);
            lbl_803381B0->flagsA90 |= 0x8000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
            lbl_803381B0->flagsC5C |= 0x8000000;
        }
        break;
    }
}
