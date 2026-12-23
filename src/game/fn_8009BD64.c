#include "game.h"

void fn_801A7E7C(GameEntity *, s32, s32, s32, s32, s32);
f32 fn_8019D6A4(void);
f32 sinf(f32);
f32 fn_801B5A0C(f32);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECScale(const GameVec3 *src, GameVec3 *dst, f32 scale);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_8009AE8C(GameEntity *entity);

typedef struct {
    u8 value0;
    u8 value1;
    u8 pad2[2];
    u32 words4[62];
} Struct802C6310;

extern s32 lbl_802C738C[];
extern Struct802C6310 lbl_802C6310;
extern const u8 lbl_8021CB84[];
extern const u8 lbl_8021CB14[];
extern const u8 lbl_8021CBBC[];
extern const u8 lbl_8021CB4C[];
extern const u8 lbl_8021CAA4[];
extern const u8 lbl_8021CADC[];
extern f32 lbl_8021C988[]; /* 8 entries; lbl_8021C9A8 follows it directly */
extern f32 lbl_8021C9A8[];

/* In states 0 to 2, moves the entity along z by timer9D4, sets its y to angle7B0 plus a sine of valueA4 (overwriting
   the rise state 1 gives it) and keeps rotation.y at angle2EC. State 0 sets this up and falls into state 1, state 1
   into state 2; state 3 counts alpha277 down to 0. Afterwards rotation.z is set from the slope between the position
   and the one at 0x25C. */
void fn_8009BD64(GameEntity *entity) {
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
    entity->valueA4 += step;
    entity->valueA8 += step;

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
        entity->valueA4 = 0.0f;
        entity->valueA8 = 0.0f;
        entity->state92++;
        /* fall through */
    case 1:
        if (entity->transform.position.y < entity->angle7B0) {
            entity->transform.position.y += step * 40.0f;
        } else {
            entity->transform.position.y = entity->angle7B0;
            entity->state92++;
        }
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
        /* fall through */
    case 2:
        entity->value78 = entity->value78 < 1.0f ? entity->value78 + step * 0.1f : 1.0f;
        entity->value7C = entity->value7C < 1.0f ? entity->value7C + step * 0.1f : 1.0f;
        entity->scale80 = entity->scale80 < 1.0f ? entity->scale80 + step * 0.1f : 1.0f;
        entity->transform.position.z += entity->timer9D4 * step;
        entity->transform.position.y = sinf(entity->valueA4 * 0.10471976f) * 100.0f + entity->angle7B0;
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
        if (entity->valueA8 >= 420.0f) {
            entity->flags8C |= 0x10;
            entity->state92++;
        }
        break;
    case 3:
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

/* State 0 sets the scale to 0.2 and falls into state 1, which grows it to 1 and moves the entity along z by timer9D4
   plus four times the result of fn_8019D6A4, until bit 0x20 of flags174 is set or valueA4 passes 300. State 2 counts
   alpha277 down to 0. */
void fn_8009C30C(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;

    fn_801A7E7C(entity, 0x10, 0x10, 0, 0x30, 0);
    entity->transform.rotation.x += fn_8019D6A4() + 1.3089969f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }
    entity->valueA4 += step;

    switch (entity->state92) {
    case 0:
        entity->flags8C |= 0x40000;
        entity->flags7A8 |= 0x10;
        entity->timer9D8 = -1.6f - fn_8019D6A4();
        entity->value78 = 0.2f;
        entity->value7C = 0.2f;
        entity->scale80 = 0.2f;
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 1:
        entity->value78 = entity->value78 < 1.0f ? entity->value78 + step * 0.1f : 1.0f;
        entity->value7C = entity->value7C < 1.0f ? entity->value7C + step * 0.1f : 1.0f;
        entity->scale80 = entity->scale80 < 1.0f ? entity->scale80 + step * 0.1f : 1.0f;
        entity->transform.position.z += (entity->timer9D4 + fn_8019D6A4() * 4.0f) * step;
        entity->transform.rotation.y = entity->angle2EC;
        entity->value796 = 0;
        if (lbl_802C6310.value0 == 1 && lbl_802C6310.value1 == 10) {
            fn_800DD9A0(entity, lbl_8021CBBC);
        } else {
            fn_800DD9A0(entity, lbl_8021CB14);
        }
        if ((entity->flags174 & 0x20) || entity->valueA4 > 300.0f) {
            entity->flags8C |= 0x10;
            entity->state92++;
            entity->flags7A8 |= 0x80000000;
        }
        break;
    case 2: {
        f32 alpha = (u32)entity->alpha277 - step * 12.8f;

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

/* State 0 waits until valueA8 runs out. State 1 picks a start velocity in offset268 from two tables, indexed by the
   frame counter, and falls into state 2, which moves the entity by that velocity, changes the velocity by the vector at
   0x7AC and ends after 300 time units or at referenceY; state 3 counts alpha277 down to 0. */
void fn_8009C61C(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;

    fn_801A7E7C(entity, 0x10, 0x10, 0, 0x30, 0);
    entity->transform.rotation.x += fn_8019D6A4() + 1.3089969f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }
    entity->valueA4 += step;

    switch (entity->state92) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->valueA8 -= step;
        if (entity->valueA8 < 0.0f) {
            entity->state92++;
        }
        break;
    case 1:
        entity->flags8C |= 0x42000;
        entity->flags8C &= ~0x5000;
        entity->transform.rotation.y = 0.0f;
        entity->transform.rotation.z = 1.5707964f;
        entity->value78 = 0.4f;
        entity->value7C = 0.4f;
        entity->scale80 = 0.4f;
        entity->offset268.x = 0.0f;
        /* `& 8`, not `% 8`: the index is 0 or 8, and 8 reads the first entry of lbl_8021C9A8. */
        entity->offset268.y = lbl_8021C988[lbl_803381B0->frameCount & 8] * 5.0f + 35.0f;
        entity->offset268.z = (entity->index9C & 1) ? -lbl_8021C9A8[lbl_803381B0->frameCount % 14]
                                                    : lbl_8021C9A8[lbl_803381B0->frameCount % 14];
        entity->value7AC = 0.0f;
        entity->angle7B0 = -1.8f;
        if (entity->offset268.z > 0.0f) {
            entity->value7B4 = -0.18f;
        } else {
            entity->value7B4 = 0.18f;
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 2: {
        GameVec3 delta;

        delta.x = delta.y = delta.z = 0.0f;
        entity->transform.rotation.y = fn_800E9124(&delta, &entity->offset268) - 1.5707964f;
        while (entity->transform.rotation.y >= GAME_PI) {
            entity->transform.rotation.y -= GAME_TAU;
        }
        while (entity->transform.rotation.y <= -GAME_PI) {
            entity->transform.rotation.y += GAME_TAU;
        }
        PSVECScale(&entity->offset268, &delta, step);
        PSVECAdd(&entity->transform.position, &delta, &entity->transform.position);
        PSVECScale((GameVec3 *)&entity->value7AC, &delta, step);
        PSVECAdd(&entity->offset268, &delta, &entity->offset268);
        if (entity->offset268.y < -8.0f) {
            entity->offset268.y = -8.0f;
        }
        if ((entity->offset268.z < 0.0f ? -entity->offset268.z : entity->offset268.z) < 0.18f) {
            entity->offset268.z = 0.0f;
            entity->value7B4 = 0.0f;
        }
        fn_800DD9A0(entity, lbl_8021CB4C);
        if (entity->valueA4 > 300.0f || entity->transform.position.y <= entity->referenceY) {
            entity->flags8C |= 0x10;
            entity->state92++;
        }
        break;
    }
    case 3: {
        f32 alpha = (u32)entity->alpha277 - step * 12.8f;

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

/* Keeps turning the entity about y and x by random steps and, unless bit 0x20 of flags7A8 is set, lets it fall with a
   speed of at most 22, stopping at referenceY when bit 0x2000 of flags8C is set. State 0 sets the entity up and falls
   into state 1, which moves it on until it is down at referenceY; state 2 waits for valueA4 to run out; state 3 sets
   the top bit of flags7A8 and calls fn_8009AE8C. */
void fn_8009CA88(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;

    entity->transform.rotation.y += fn_8019D6A4() + 1.3089969f;
    while (entity->transform.rotation.y >= GAME_PI) {
        entity->transform.rotation.y -= GAME_TAU;
    }
    while (entity->transform.rotation.y <= -GAME_PI) {
        entity->transform.rotation.y += GAME_TAU;
    }
    entity->transform.rotation.x += fn_8019D6A4() + 0.2617994f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }

    if (!(entity->flags7A8 & 0x20)) {
        entity->value7EC -= step * 1.8f;
        if (entity->value7EC < -22.0f) {
            entity->value7EC = -22.0f;
        }
        entity->transform.position.y += entity->value7EC * step;
        if ((entity->flags8C & 0x2000) && entity->transform.position.y <= entity->referenceY) {
            entity->value260 = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->transform.position.y = entity->referenceY;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
    }

    switch (entity->state92) {
    case 0:
        entity->flags9B6 |= 1;
        entity->flags8C |= 0x50000;
        entity->value78 = 1.0f;
        entity->value7C = 1.0f;
        entity->scale80 = 1.0f;
        entity->state92++;
        /* fall through */
    case 1:
        entity->value796 = 0;
        fn_800DD9A0(entity, lbl_8021CAA4);
        fn_800FE808(entity, step * 5.0f, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY) {
            entity->flags9B6 &= ~1;
            entity->transform.position.y = entity->referenceY;
            entity->valueA4 = 180.0f;
            entity->state92++;
        }
        entity->flags7A8 &= ~0x10;
        PSVECAdd(&entity->transform.position, (GameVec3 *)&entity->value7AC, &entity->transform.position);
        break;
    case 2:
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            entity->state92++;
            entity->value796 = 0;
            fn_800DD9A0(entity, lbl_8021CADC);
        }
        break;
    case 3:
        entity->flags8C &= ~0x9004;
        entity->flags7A8 |= 0x10;
        entity->flags7A8 |= 0x80000000;
        fn_8009AE8C(entity);
        break;
    }
    entity->state830 = 0;
}
