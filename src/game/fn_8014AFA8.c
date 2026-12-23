#include "game.h"
#include "game_entity.h"

/* The entity fn_800F4A14(0x1C, 0) finds, by offset; it holds two other entities at 0x818 and 0x81C. */
typedef struct LinkOwner {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0x818 - 0x93];
    GameEntity *entity818;
    GameEntity *entity81C;
} LinkOwner;

extern GameEntity lbl_802C6280;

s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
LinkOwner *fn_800F4A14(s32, s32);
void fn_800D75D4(s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
GameEntity *fn_8009F8A4(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);

/* Runs two state counters each call. state91: 0 calls fn_800050EC and fn_80004FF8 and sets bit 0x40000 of flags790 on
 * the entity fn_8009F8A4(0x30, 0) finds; 1 waits until the entity fn_800F4A14(0x1C, 0) finds has kind90 1 and state92
 * above 1; 2 counts valueA4 down from 60; 3 moves this entity on to state 2, 0. state92 makes two fn_800F93A4 calls on
 * the player, the second once referenceY equals position184.y. When fn_8018AC50 returns nonzero the counters are
 * skipped: if fn_800F4A14(0x1C, 0) finds its entity, the state bytes of the entities are set directly and this entity
 * goes to state 2, 0. */
void fn_8014AFA8(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    LinkOwner *owner;
    GameEntity *other;

    if (fn_8018AC50(e, NULL, NULL)) {
        owner = fn_800F4A14(0x1C, 0);
        if (owner != NULL) {
            other = owner->entity818;
            owner->state92 = 2;
            other->state91 = 1;
            other = owner->entity81C;
            other->state91 = 2;
            fn_800D75D4(0xD);
            fn_800FE8C0(e, 2, 0);
        }
        return;
    }

    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1226.0f, 180.0f, 2450.0f, 0.43f, 3.67f, 360.0f);
        other = fn_8009F8A4(0x30, 0);
        if (other != NULL) {
            fn_800D75D4(0xD);
            other->flags790 |= 0x40000;
            e->state91++;
        }
        break;
    case 1:
        owner = fn_800F4A14(0x1C, 0);
        if (owner != NULL && owner->kind90 == 1 && owner->state92 > 1) {
            e->valueA4 = 60.0f;
            e->state91++;
        }
        break;
    case 2:
        e->valueA4 -= 1.0f;
        if (e->valueA4 < 0.0f) {
            e->state91++;
        }
        break;
    case 3:
        fn_800FE8C0(e, 2, 0);
        break;
    }

    switch (e->state92) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 0xA);
        } else {
            fn_800F93A4(player, 0, 0, 1, 0xF);
        }
        e->state92++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 1, 0xA);
            e->state92++;
        }
        break;
    }
}
