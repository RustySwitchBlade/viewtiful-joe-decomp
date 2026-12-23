#include "game.h"

/* The player object, as far as fn_800EAF64 reads it. */
typedef struct Player {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0xF4 - 0x92];
    f32 valueF4;
    u8 padF8[0x10E7 - 0xF8];
    u8 flags10E7;
} Player;

#define PLAYER ((Player *)&lbl_802C6280)

extern void (*lbl_802254AC[])(GameEntity *);
extern u8 lbl_802254B8[];

void fn_800DD9A0(GameEntity *entity, void *table);
int fn_800E348C(GameEntity *, s32, s32, s32, s32);
int fn_800E36CC(GameEntity *);
void fn_800EA618(void *, void *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80129D10(s32, s32);

void fn_800EADE0(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    s8 level;

    entity->flags8C = (entity->flags8C | 0x700) & ~0x9000;
    if (entity->state95 != 0) {
        entity->transform.rotation.y = -1.5707964f;
        fn_800FE8C0(entity, 1, 2);
        return;
    }
    entity->transform.rotation.x = 1.5707964f;
    fn_800DD9A0(entity, lbl_802254B8);
    entity->value78 = 0.6f;
    entity->value7C = 0.6f;
    entity->scale80 = 0.6f;
    if (entity->state94 == 0xF7) {
        entity->flags17C &= ~0x78000000;
        level = *((s8 *)lbl_803381B0 + 0x160);
        if (level == 0) {
            entity->flags17C |= 0x40000000;
        } else if (level == 6) {
            entity->flags17C |= 0x20000000;
        } else if (level == 7) {
            entity->flags17C |= 0x08000000;
        } else if (level == 8) {
            entity->flags17C |= 0x10000000;
        }
    }
    fn_800E348C(entity, 0, 0, 1, 0);
    if (player->kind90 == 2) {
        fn_800FE8C0(entity, 2, 0);
    } else {
        fn_800FE8C0(entity, 1, 0);
    }
}

void fn_800EAF2C(GameEntity *entity) {
    lbl_802254AC[entity->state91](entity);
}

/* state92: 0 raises value78, value7C and scale80 towards 1 until 0x1 is set in the player's flags10E7, 1 makes two
   calls and goes on, 2 waits for 0x2. 0x2 (also in state 0) clears the position, passes the player to
   fn_800EA618 and sets state 3. Every call ends with fn_800FE8C0 if the player's kind90 is 2, 6 or 1 with a state91
   other than 0x11, or if its valueF4 is 8 or more with 0x2 set. */
void fn_800EAF64(GameEntity *e) {
    Player *player = PLAYER;

    switch (e->state92) {
    case 0:
        if (e->value78 < 1.0f) {
            e->value78 += 0.01f;
        } else {
            e->value78 = 1.0f;
        }
        if (e->value7C < 1.0f) {
            e->value7C += 0.01f;
        } else {
            e->value7C = 1.0f;
        }
        if (e->scale80 < 1.0f) {
            e->scale80 += 0.01f;
        } else {
            e->scale80 = 1.0f;
        }
        if (player->flags10E7 & 2) {
            fn_80129D10(0, 0x3C);
            e->transform.position.x = 0.0f;
            e->transform.position.y = 0.0f;
            e->transform.position.z = 0.0f;
            fn_800E348C(e, 1, 0, 0, 6);
            fn_800EA618(&e->unk250, player, 7);
            e->state92 = 3;
        } else if (player->flags10E7 & 1) {
            e->state92++;
        }
        break;
    case 1:
        fn_800E348C(e, 1, 0, 0, 6);
        fn_80129D10(0, 0x3C);
        e->state92++;
        /* fall through */
    case 2:
        if (player->flags10E7 & 2) {
            e->transform.position.x = 0.0f;
            e->transform.position.y = 0.0f;
            e->transform.position.z = 0.0f;
            fn_800E348C(e, 1, 0, 0, 6);
            fn_800EA618(&e->unk250, player, 7);
            e->state92 = 3;
        }
        break;
    }
    fn_800E36CC(e);
    if (player->kind90 == 1 && player->state91 != 0x11) {
        fn_800FE8C0(e, 2, 0);
    } else if (player->kind90 == 2 || player->kind90 == 6) {
        fn_800FE8C0(e, 2, 0);
    } else if ((u32)player->valueF4 > 7 && (player->flags10E7 & 2)) {
        fn_800FE8C0(e, 1, 1);
    }
}
