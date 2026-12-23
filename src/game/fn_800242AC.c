/*
 * fn_800242AC: a five-state enemy routine (switch on state92), sibling of fn_80023F88 in
 * fn_80023AC4.c. States 0-1 walk at the player and pick an attack; states 2-4 jump at the player,
 * or at a fixed point when the two stand in different areas (fn_80027DD4), then pick an attack on landing.
 *
 * Matching aids (they reproduce the original's code; none is evidence of the original spelling):
 *  - The float constants are read from the original's pool (extern const f32 lbl_X[], value in the
 *    comment beside each) instead of being written as literals. With literals every instruction
 *    still matches, but the unit then owns the pool 801F8148..801F81B4, which holds the int-to-float
 *    double and is padded to 8 bytes, over fn_80024CA8's first constant at 801F81B4. So the literal
 *    version only links in one unit with fn_80024CA8 (the original file evidently held both). As
 *    written here the unit owns only the double at 801F8150, like fn_8004B770.c.
 *  - State 2 repeats the block that copies the player's position, as state 0 does: the extra uses
 *    put `player` in r29 and `area` in r28. The compiler merges the two blocks.
 *  - The last if/else has identical arms: the original keeps its compare with no branch.
 */
#include "game.h"
#include "game_entity.h"

/* value7D8 steps 0, 1, 2 through three attacks, value7D9 counts jumps. */

typedef f32 Mtx34[3][4];

int fn_80027DD4(GameEntity* entity);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_800FE8C0(GameEntity* entity, int a, int b);
f32 fn_800E9124(const GameVec3* a, const GameVec3* b);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3* in, GameVec3* out);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
f32 sqrtf(f32 x);

extern s16 lbl_802153D8[];

/* The function's constants, left in the original's data. */
extern const f32 lbl_801F8148[]; /* 0.0f */
extern const f32 lbl_801F8158[]; /* 1900.0f */
extern const f32 lbl_801F815C[]; /* 3000.0f */
extern const f32 lbl_801F8160[]; /* 120.0f */
extern const f32 lbl_801F8164[]; /* 0.10471976f */
extern const f32 lbl_801F8168[]; /* 3.1415927f */
extern const f32 lbl_801F816C[]; /* 6.2831855f */
extern const f32 lbl_801F8170[]; /* -3.1415927f */
extern const f32 lbl_801F8174[]; /* 6.0f */
extern const f32 lbl_801F8178[]; /* 600.0f */
extern const f32 lbl_801F817C[]; /* 1.8f */
extern const f32 lbl_801F8180[]; /* 3100.0f */
extern const f32 lbl_801F8184[]; /* 1.5707964f */
extern const f32 lbl_801F8188[]; /* 580.0f */
extern const f32 lbl_801F818C[]; /* 19.2f */
extern const f32 lbl_801F8190[]; /* 280.0f */
extern const f32 lbl_801F8194[]; /* 16.0f */
extern const f32 lbl_801F8198[]; /* 12.8f */
extern const f32 lbl_801F819C[]; /* 27.2f */
extern const f32 lbl_801F81A0[]; /* 5.0f */
extern const f32 lbl_801F81A4[]; /* 200.0f */
extern const f32 lbl_801F81A8[]; /* 3.6f */
extern const f32 lbl_801F81AC[]; /* 7.2f */
extern const f32 lbl_801F81B0[]; /* 1.4f */

void fn_800242AC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int playerArea;
    int area;
    Mtx34 m;
    GameVec3 v;
    f32 dist;
    int d;

    playerArea = fn_80027DD4(player);
    area = fn_80027DD4(entity);
    switch (entity->state92) {
    case 0:
        if (!(entity->flags174 & 0x80)) {
            goto state2;
        }
        fn_800E348C(entity, 2, 0, 1, 4);
        fn_80129E1C(entity, 0xD, 0);
        if (area == playerArea) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (area != 3) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (playerArea == 0) {
            entity->value7AC = lbl_801F8148[0];
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = lbl_801F8158[0];
        } else if (playerArea == 2) {
            entity->value7AC = lbl_801F8148[0];
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = lbl_801F815C[0];
        } else {
            entity->value7AC = lbl_801F8148[0];
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = lbl_802153D8[3];
        }
        entity->target7B8.x = -fn_800E9124(&entity->transform.position, (GameVec3*)&entity->value7AC);
        entity->target7B8.y = lbl_801F8148[0];
        entity->target7B8.z = lbl_801F8148[0];
        entity->valueA4 = lbl_801F8160[0];
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * lbl_801F8164[0]);
        while (entity->transform.rotation.y >= lbl_801F8168[0]) {
            entity->transform.rotation.y -= lbl_801F816C[0];
        }
        while (entity->transform.rotation.y <= lbl_801F8170[0]) {
            entity->transform.rotation.y += lbl_801F816C[0];
        }
        v.x = lbl_801F8148[0];
        v.y = lbl_801F8148[0];
        v.z = step * lbl_801F8174[0];
        fn_800F89C4(m, entity->target7B8);
        PSMTXMultVec(m, &v, &v);
        entity->transform.position.x += v.x;
        entity->transform.position.y += v.y;
        entity->transform.position.z += v.z;
        entity->valueA4 -= step;
        if (sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position)) < lbl_801F8178[0]) {
            if ((s32)lbl_803381B0->flagsA90 < 0) {
                if (entity->value7D8 == 0) {
                    fn_800FE8C0(entity, 1, 7);
                } else if (entity->value7D8 == 1) {
                    fn_800FE8C0(entity, 1, 4);
                } else {
                    fn_800FE8C0(entity, 1, 3);
                }
                if (++entity->value7D8 > 2) {
                    entity->value7D8 = 0;
                }
            } else {
                if (entity->count7D4 != 0) {
                    fn_800FE8C0(entity, 1, 3);
                } else {
                    fn_800FE8C0(entity, 1, 7);
                }
                entity->count7D4 ^= 1;
            }
        } else if (entity->valueA4 < lbl_801F8148[0]) {
            if ((s32)lbl_803381B0->flagsA90 < 0) {
                if (entity->value7D8 == 0) {
                    fn_800FE8C0(entity, 1, 7);
                } else if (entity->value7D8 == 1) {
                    fn_800FE8C0(entity, 1, 4);
                } else {
                    fn_800FE8C0(entity, 1, 3);
                }
                if (++entity->value7D8 > 2) {
                    entity->value7D8 = 0;
                }
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        } else if (!(entity->flags174 & 0x80)) {
            entity->state92 = 2;
        }
        entity->value7EC = step * lbl_801F817C[0];
        break;
    case 2:
    state2:
        fn_80129E1C(entity, 2, 0);
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0x16, 0);
        } else {
            fn_80129E1C(entity, 0x1B, 0);
        }
        entity->state92 = 2;
        entity->state93 = 0;
        entity->value7D9++;
        if (area == playerArea) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (area != 3) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else {
            if (playerArea == 0) {
                entity->value7AC = lbl_801F8148[0];
                entity->angle7B0 = lbl_802153D8[2];
                entity->value7B4 = lbl_801F8158[0];
            } else if (playerArea == 2) {
                entity->value7AC = lbl_801F8148[0];
                entity->angle7B0 = lbl_802153D8[2];
                entity->value7B4 = lbl_801F8180[0];
            } else {
                entity->value7AC = lbl_801F8148[0];
                entity->angle7B0 = lbl_802153D8[2];
                entity->value7B4 = lbl_802153D8[3];
            }
            entity->state93 = 1;
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0x16, 0);
        } else {
            fn_80129E1C(entity, 0x1B, 0);
        }
        fn_800E348C(entity, 4, 0, 0, 4);
        if (entity->transform.rotation.y < lbl_801F8184[0]) {
            entity->transform.rotation.y = lbl_801F8148[0];
        } else {
            entity->transform.rotation.y = lbl_801F8168[0];
        }
        entity->state7E7 = 1;
        if (area == playerArea) {
            if (player->referenceY >= lbl_801F8188[0]) {
                entity->value7EC = lbl_801F818C[0];
            } else if (player->referenceY >= lbl_801F8190[0]) {
                entity->value7EC = lbl_801F8194[0];
            } else {
                entity->value7EC = lbl_801F8198[0];
            }
        } else if (player->transform.position.y > entity->transform.position.y && area == 3) {
            entity->value7EC = lbl_801F819C[0];
        } else {
            entity->value7EC = lbl_801F8198[0];
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= lbl_801F8184[0]) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        entity->state92++;
    case 3:
        if (entity->value7EC <= step * lbl_801F81A0[0]) {
            fn_800E348C(entity, 5, 0, 0, 4);
            entity->state92++;
        }
    case 4:
        fn_800E36CC(entity);
        d = (int)(entity->transform.position.z - entity->value7B4);
        d = d < 0 ? -d : d;
        if ((f32)d < lbl_801F81A4[0] && entity->state93 != 0) {
            fn_800FE808(entity, step * lbl_801F81A8[0], entity->transform.rotation.y);
        } else {
            fn_800FE808(entity, step * lbl_801F81AC[0], entity->transform.rotation.y);
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 && entity->value7EC <= lbl_801F8148[0]) {
            fn_80129E1C(entity, 0x17, 0);
            dist = sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position));
            if ((s32)lbl_803381B0->flagsA90 < 0) {
                if (entity->value7D8 == 0) {
                    fn_800FE8C0(entity, 1, 7);
                } else if (entity->value7D8 == 1) {
                    fn_800FE8C0(entity, 1, 4);
                } else {
                    fn_800FE8C0(entity, 1, 3);
                }
                if (++entity->value7D8 > 2) {
                    entity->value7D8 = 0;
                }
            } else if (entity->value7D9 > 4) {
                fn_800FE8C0(entity, 1, 3);
            } else if (dist < lbl_801F8178[0]) {
                fn_800FE8C0(entity, 1, 7);
            } else if (entity->flags174 & 0x80) {
                if (entity->value7D8 != 0) {
                    fn_800FE8C0(entity, 1, 3);
                } else {
                    fn_800FE8C0(entity, 1, 7);
                }
                entity->value7D8 = (entity->value7D8 + 1) & 1;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        } else {
            if (entity->value7EC > lbl_801F8148[0]) {
                entity->value7EC += step * lbl_801F81B0[0];
            } else {
                entity->value7EC += step * lbl_801F81B0[0];
            }
        }
        break;
    }
}
