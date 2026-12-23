#include "game.h"
#include "game_entity.h"

#define GAME ((GameView *)lbl_803381B0)

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0x104];
    u32 flags104;
    u8 pad108[0xA78 - 0x108];
    u32 flagsA78;
    u8 padA7C[0xA8C - 0xA7C];
    u32 flagsA8C;
    u8 padA90[0x1BFC - 0xA90];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x52430 - 0x1C04];
    u16 value52430;
    u8 pad52432[0x52484 - 0x52432];
    f32 value52484;
} GameView;

/* The object fn_8006DAE8 updates; only the fields used here. */
typedef struct LinkedObject {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x15B - 0x91];
    u8 mode15B;
    u8 pad15C[0x2D4 - 0x15C];
    f32 referenceY;
    u8 pad2D8[0x304 - 0x2D8];
    s32 id304;
    u8 pad308[0x795 - 0x308];
    s8 value795;
    u8 pad796[0x7A8 - 0x796];
    s32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
    f32 speed7EC;
    f32 speed7F0;
    u8 pad7F4[0x800 - 0x7F4];
    s32 sound800;
    s32 sound804;
    s32 sound808;
    u8 pad80C[0xA14 - 0x80C];
    u32 flagsA14;
    u8 padA18[0x1060 - 0xA18];
    GameEntity *links1060[6]; /* links1060[5] is at 0x1074 */
} LinkedObject;

extern void (*lbl_802194F0[])(LinkedObject *); /* indexed by state90 */

void fn_800E9730(s32 id, GameVec3 *delta, s32 mode, u32 flags);
void fn_800A28EC(LinkedObject *e, int a);
void fn_8019C7CC(void *);
void fn_8019C5C0(void *);
void fn_800A26D0(LinkedObject *e);
void fn_801A8DA8(LinkedObject *e);
void fn_8018A990(s32);
s32 fn_8012A0C4(u16, s32);
void fn_801208B0(s32 handle);
void fn_800DD4C4(LinkedObject *e);

/* Sets or clears bit 0x1000 of the game's word A8C from the player's id30C and height. While mode15B is 0, lowers
   links1060[0] to no less than 200 above the referenceY of links1060[5], then runs the handler for state90. With the
   top bit of flags7A8 set, unlinks the linked objects and this one instead of calling fn_800DD4C4. */
void fn_8006DAE8(LinkedObject *e)
{
    f32 dt = GAME->value52484;
    GameVec3 delta = { 0.0f, 0.0f, 0.0f };
    GameEntity *player = &lbl_802C6280;
    s16 i;

    if (e->id304 == player->id30C && player->transform.position.y == player->referenceY) {
        e->flagsA14 |= 0x04000000;
        GAME->flagsA8C &= ~0x1000;
    } else {
        if (e->flagsA14 & 0x04000000) {
            GAME->flagsA8C |= 0x1000;
        }
        if (player->transform.position.y == player->referenceY) {
            GAME->flagsA8C &= ~0x1000;
            e->flagsA14 &= ~0x04000000;
        }
    }
    if (GAME->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (e->links1060[5] != NULL && e->links1060[0] != NULL) {
            if (!(e->flags7A8 & 0x20)) {
                e->speed7EC -= dt * 1.8f;
                if (e->speed7EC < -22.0f) {
                    e->speed7EC = -22.0f;
                }
                e->links1060[0]->transform.position.y += e->speed7EC * dt;
                delta.y = e->speed7EC * dt;
                fn_800E9730(e->id304, &delta, 1, 0);
            }
            if (e->links1060[0]->transform.position.y < e->links1060[5]->referenceY + 200.0f) {
                e->links1060[0]->transform.position.y = e->links1060[0]->value260 = e->links1060[5]->referenceY + 200.0f;
                e->referenceY = e->links1060[5]->referenceY;
                e->flags7E8 = 0;
                e->speed7EC = 0.0f;
                e->speed7F0 = 0.0f;
                e->state7E7 = 0;
            }
        }
        lbl_802194F0[e->state90](e);
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if (e->flags7A8 < 0) {
        fn_8019C7CC(e->links1060[0]);
        for (i = 1; i <= 5; i++) {
            fn_8019C5C0(e->links1060[i]);
        }
        GAME->flagsA78 &= ~0x00800000;
        fn_800A26D0(e);
        fn_801A8DA8(e);
        GAME->flags104 &= ~0x8000;
        GAME->value1BFC = 1.0f;
        GAME->value1C00 = 1.0f;
        fn_8018A990(1);
        if (fn_8012A0C4(e->value795, 1) != 0) {
            fn_801208B0(e->sound800);
        }
        if (fn_8012A0C4(e->value795, 2) != 0) {
            fn_801208B0(e->sound804);
        }
        if (fn_8012A0C4(e->value795, 3) != 0) {
            fn_801208B0(e->sound808);
        }
        fn_8019C5C0(e);
    } else {
        fn_800DD4C4(e);
    }
}
