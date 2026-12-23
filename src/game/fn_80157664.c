#include "game.h"

/* An entity with the pointer at 0x304, which game_entity.h does not name yet. */
typedef struct {
    u8 pad0[0x184];
    GameVec3 position184;
    u8 pad190[0x304 - 0x190];
    u32 *flags304;
} Entity304;

typedef struct {
    u8 pad0[0x114];
    GameEntity *obj114;
    u8 pad118[0x124 - 0x118];
    Entity304 *obj124;
    GameEntity *obj128;
    Entity304 *obj12C;
} Ctl57664;

GameEntity *fn_800E99CC(u32 *id, GameEntity *entity, int selector);
void fn_800E9730(u32 *id, const GameVec3 *delta, int mode, u32 flags);
void *fn_8009F844(s32);
void fn_800FE8C0(void *, s32, s32);

/*
 * Lowers obj124 while flag 0x100000 in flags174 of obj128 or of the player is set and that entity's id30C equals
 * obj124's word at 0x304, raises it otherwise (height -50 to -20), and passes the step to fn_800E9730. hit is 1 for the
 * player, else 2 for obj128. obj114's state91 becomes 3 below -50, or below -21 while hit is 2, and 4 otherwise. Bit
 * 0x04000000 of obj12C's flag word is cleared in state 3 while hit is 2 and set above -20. While flag 0x2000 in flagsA8C
 * is set and 0x08000000 in flagsA70 is clear, obj128's flag 0x08000000 in flagsA14 follows whether its z is below
 * obj124's; if it isn't, value9EC gets obj124's z.
 */
void fn_80157664(Ctl57664 *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj128 = e->obj128;
    Entity304 *obj124 = e->obj124;
    GameEntity *obj114 = e->obj114;
    GameVec3 delta = {0.0f};
    Entity304 *obj12C = e->obj12C;
    s32 hit = 0;
    void *found;

    if ((obj128->flags174 & 0x100000) && fn_800E99CC(obj124->flags304, obj128, 0) != NULL) {
        hit = 2;
    }
    if ((player->flags174 & 0x100000) && fn_800E99CC(obj124->flags304, player, 0) != NULL) {
        hit = 1;
    }
    if (hit != 0) {
        obj124->position184.y -= step * 0.4f;
        delta.y = step * -0.4f;
        fn_800E9730(obj124->flags304, &delta, 0, 0);
    } else {
        obj124->position184.y += step * 0.4f;
        delta.y = step * 0.4f;
        fn_800E9730(obj124->flags304, &delta, 0, 0);
    }
    if (obj124->position184.y < -50.0f || (obj124->position184.y < -21.0f && hit == 2)) {
        if (hit == 2 && obj12C != NULL) {
            *obj12C->flags304 &= ~0x04000000;
        }
        if (obj124->position184.y < -50.0f) {
            obj124->position184.y = -50.0f;
        }
        delta.y = 0.0f;
        obj114->state91 = 3;
    } else {
        obj114->state91 = 4;
    }
    if (obj124->position184.y > -20.0f) {
        if (obj12C != NULL) {
            *obj12C->flags304 |= 0x04000000;
        }
        delta.y = 0.0f;
        obj124->position184.y = -20.0f;
    }
    if ((lbl_803381B0->flagsA8C & 0x2000) && !(lbl_803381B0->flagsA70 & 0x08000000)) {
        if (obj128->position184.z < obj124->position184.z) {
            obj128->flagsA14 |= 0x08000000;
        } else {
            obj128->flagsA14 &= ~0x08000000;
            obj128->value9EC = obj124->position184.z;
            found = fn_8009F844(0xB1);
            if (found != NULL) {
                fn_800FE8C0(found, 3, 0);
            }
        }
    }
}
