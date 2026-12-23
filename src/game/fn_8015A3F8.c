#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xD8 - 0x9E];
    struct Actor *actorD8;
} Ctl;

typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x174 - 0x6C];
    u32 flags174;
    u8 pad178[0x184 - 0x178];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 angle194;
    u8 pad198[0x2D4 - 0x198];
    f32 referenceY;
    u8 pad2D8[0x7EC - 0x2D8];
    f32 value7EC;
} Actor;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0x1AF4 - 0xA7C];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1BFC - 0x1B00];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x52484 - 0x1C04];
    f32 value52484;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_801599D0(void);
void fn_800FE8C0(Ctl *, s32, s32);

/* Steps the actor at 0xD8 through a sequence indexed by state92; the last step advances state91.
 * Step 1 continues into step 2. */
void fn_8015A3F8(Ctl *e)
{
    f32 step = GW->value52484;
    GameEntity *player = &lbl_802C6280;
    Actor *actor = e->actorD8;

    switch (e->state92) {
    case 0:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1726.0f, 430.0f, 630.0f, 0.5f, 1.75f, 310.0f);
        fn_800E348C(actor, 4, 0, 0, 6);
        player->position184.z = 910.0f;
        actor->value7EC = 12.0f;
        e->state92++;
        break;
    case 1:
        if (actor->position184.y < 313.0f) {
            if (actor->value7EC < 0.0f) {
                fn_800050EC(0, 0, 0);
                fn_80004FF8(1949.0f, 150.0f, 678.0f, 0.19f, 9.25f, 490.0f);
                fn_800E348C(actor, 5, 0, 0, 6);
                actor->angle194 = 3.1415927f;
                e->state92++;
            }
        } else {
            fn_800050EC(0, 0, 1);
            GW->cameraTarget1AF4 = actor->position60;
            GW->cameraTarget1AF4.y += 100.0f;
        }
        /* fall through */
    case 2:
        e->timer9C++;
        actor->value7EC += step * 1.4f;
        actor->position184.z -= 3.0f;
        if (actor->position184.y == actor->referenceY) {
            e->state92++;
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_801599D0();
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 2.0f;
        GW->value1C00 = 2.0f;
        fn_800E348C(actor, 0x1B, 0, 0, 5);
        e->timer9C = 0;
        e->state92++;
        break;
    case 4:
        if (actor->flags174 & 0x10000) {
            fn_800E348C(actor, 0x1C, 0, 0, 5);
            e->state92++;
        }
        break;
    case 5:
        if (++e->timer9C == 0x273) {
            fn_800FE8C0(e, e->state90, ++e->state91);
        }
        break;
    }
}
