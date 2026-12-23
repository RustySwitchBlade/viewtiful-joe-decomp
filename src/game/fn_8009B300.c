#include "game.h"

void fn_801A7E7C(GameEntity *, s32, s32, s32, s32, s32);
f32 fn_8019D6A4(void);
f32 fn_801B5A0C(f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
f32 PSVECMag(GameVec3 *);
void fn_800DD9A0(GameEntity *, const void *);

extern s32 lbl_802C738C[];
extern const u8 lbl_8021CB84[];
extern const u8 lbl_8021CAA4[];

/* Turns the offset at 0x7C4 about x by timer9D4, adds the vector at 0x7AC, both scaled by timer9D8, turns the sum
   about y by angle2EC and puts the entity there, relative to target7B8. State 0 sets this up and falls into state 1,
   which also raises the values at 0x78-0x80 to 1; state 2 turns faster and counts alpha277 down to 0. */
void fn_8009B300(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;

    fn_801A7E7C(entity, 0x10, 0x10, 0, 0x30, 0);
    entity->transform.rotation.x += fn_8019D6A4() + 1.3089969f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }

    switch (entity->state92) {
    case 0:
        entity->flags8C &= ~0x40000;
        entity->flags7A8 |= 0x10;
        fn_800067D0(entity->group794, 0x80000, &entity->transform.position, 0, 0,
                    &entity->transform.position, 0, 0);
        entity->value78 = 0.1f;
        entity->value7C = 0.1f;
        entity->scale80 = 0.1f;
        entity->timer9D4 = 0.0f;
        entity->timer9D8 = 0.0f;
        entity->target7B8.x = entity->transform.position.x;
        entity->target7B8.y = entity->transform.position.y;
        entity->target7B8.z = entity->transform.position.z;
        entity->state92++;
        /* fall through */
    case 1: {
        GameVec3 offset;
        GameVec3 scaled;
        GameMatrix matrix;

        entity->value78 = entity->value78 < 1.0f ? entity->value78 + step * 0.02f : 1.0f;
        entity->value7C = entity->value7C < 1.0f ? entity->value7C + step * 0.02f : 1.0f;
        entity->scale80 = entity->scale80 < 1.0f ? entity->scale80 + step * 0.02f : 1.0f;
        entity->transform.rotation.y = entity->angle2EC;
        while (entity->transform.rotation.y >= GAME_PI) {
            entity->transform.rotation.y -= GAME_TAU;
        }
        while (entity->transform.rotation.y <= -GAME_PI) {
            entity->transform.rotation.y += GAME_TAU;
        }
        entity->timer9D4 -= step * 0.05235988f;
        entity->timer9D8 += step * 25.0f;
        while (entity->timer9D4 >= GAME_TAU) {
            entity->timer9D4 -= GAME_TAU;
        }
        while (entity->timer9D4 <= -GAME_TAU) {
            entity->timer9D4 += GAME_TAU;
        }
        PSMTXRotRad(matrix, 'x', entity->timer9D4);
        PSMTXMultVec(matrix, (GameVec3 *)&entity->value7C4, &offset);
        PSVECScale(&offset, &offset, entity->timer9D8);
        PSVECScale((GameVec3 *)&entity->value7AC, &scaled, entity->timer9D8);
        PSVECAdd(&scaled, &offset, &offset);
        PSMTXRotRad(matrix, 'y', entity->angle2EC);
        PSMTXMultVec(matrix, &offset, &offset);
        PSVECAdd(&entity->target7B8, &offset, &entity->transform.position);
        entity->value796 = 0;
        if (lbl_802C738C[0] <= 0) {
            fn_800DD9A0(entity, lbl_8021CB84);
        }
        entity->valueA4 += step;
        if (PSVECMag(&entity->transform.position) > 2000.0f) {
            entity->state92++;
        }
        break;
    }
    case 2: {
        GameVec3 offset;
        GameVec3 scaled;
        GameMatrix matrix;
        f32 alpha;

        entity->transform.rotation.y = entity->angle2EC;
        while (entity->transform.rotation.y >= GAME_PI) {
            entity->transform.rotation.y -= GAME_TAU;
        }
        while (entity->transform.rotation.y <= -GAME_PI) {
            entity->transform.rotation.y += GAME_TAU;
        }
        entity->timer9D4 -= step * 0.08726646f;
        entity->timer9D8 += step * 25.0f;
        while (entity->timer9D4 >= GAME_TAU) {
            entity->timer9D4 -= GAME_TAU;
        }
        while (entity->timer9D4 <= -GAME_TAU) {
            entity->timer9D4 += GAME_TAU;
        }
        PSMTXRotRad(matrix, 'x', entity->timer9D4);
        PSMTXMultVec(matrix, (GameVec3 *)&entity->value7C4, &offset);
        PSVECScale(&offset, &offset, entity->timer9D8);
        PSVECScale((GameVec3 *)&entity->value7AC, &scaled, entity->timer9D8);
        PSVECAdd(&scaled, &offset, &offset);
        PSMTXRotRad(matrix, 'y', entity->angle2EC);
        PSMTXMultVec(matrix, &offset, &offset);
        PSVECAdd(&entity->target7B8, &offset, &entity->transform.position);
        entity->value796 = 0;
        fn_800DD9A0(entity, lbl_8021CAA4);
        alpha = (u32)entity->alpha277 - step * 25.6f;
        if (alpha <= 0.0f) {
            entity->alpha277 = 0;
            entity->flags7A8 |= 0x80000000;
        } else {
            entity->alpha277 = alpha;
        }
        break;
    }
    }
    entity->state830 = 0;
}

/* Moves the entity along z by timer9D4 plus a random part and raises its y to angle7B0, with rotation.y at angle2EC.
   Afterwards rotation.z is set from the slope between the position and the one at 0x25C. State 0 sets this up and
   falls into state 1, which lasts until valueA4 has run out; state 2 counts alpha277 down to 0. */
void fn_8009B938(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 delta;

    fn_801A7E7C(entity, 0x10, 0x10, 0, 0x30, 0);
    entity->transform.rotation.x += fn_8019D6A4() + 1.3089969f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }

    switch (entity->state92) {
    case 0:
        entity->flags8C |= 0x40000;
        entity->flags7A8 |= 0x10;
        lbl_803381B0->flagsA78 |= 0x800000;
        lbl_803381B0->value1BC8 = 150.0f;
        entity->timer9D8 = -1.2f;
        entity->value78 = 0.4f;
        entity->value7C = 0.4f;
        entity->scale80 = 0.4f;
        entity->valueA4 = 420.0f;
        entity->state92++;
        /* fall through */
    case 1:
        entity->transform.position.y = entity->transform.position.y < entity->angle7B0
                                           ? entity->transform.position.y + step * 40.0f
                                           : entity->angle7B0;
        entity->value78 = entity->value78 < 1.0f ? entity->value78 + step * 0.1f : 1.0f;
        entity->value7C = entity->value7C < 1.0f ? entity->value7C + step * 0.1f : 1.0f;
        entity->scale80 = entity->scale80 < 1.0f ? entity->scale80 + step * 0.1f : 1.0f;
        entity->transform.position.z += (entity->timer9D4 + fn_8019D6A4() * 4.0f) * step;
        entity->transform.rotation.y = entity->angle2EC;
        while (entity->transform.rotation.y >= GAME_PI) {
            entity->transform.rotation.y -= GAME_TAU;
        }
        while (entity->transform.rotation.y <= -GAME_PI) {
            entity->transform.rotation.y += GAME_TAU;
        }
        entity->value796 = 0;
        if (lbl_802C738C[0] <= 0) {
            fn_800DD9A0(entity, lbl_8021CB84);
        }
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            entity->flags8C |= 0x10;
            entity->state92++;
        }
        break;
    case 2:
        entity->value796 = 0;
        if (entity->alpha277 <= 15) {
            entity->alpha277 = 0;
            entity->flags7A8 |= 0x80000000;
        } else {
            entity->alpha277 -= 15;
        }
        break;
    }

    PSVECSubtract(&entity->transform.position, (GameVec3 *)&entity->value25C, &delta);
    if (delta.y != 0.0f || delta.z != 0.0f) {
        if (entity->transform.rotation.y < 0.0f) {
            entity->transform.rotation.z = fn_801B5A0C(delta.y / delta.z);
        } else {
            entity->transform.rotation.z = -fn_801B5A0C(delta.y / delta.z);
        }
        while (entity->transform.rotation.z >= GAME_PI) {
            entity->transform.rotation.z -= GAME_TAU;
        }
        while (entity->transform.rotation.z <= -GAME_PI) {
            entity->transform.rotation.z += GAME_TAU;
        }
    }
    entity->state830 = 0;
}
