/* While bit 0x20 of flags7A8 is clear, lowers value7EC by timer9D8 (not below -22) and moves the entity along y by it,
   stopping at referenceY if bit 0x2000 of flags8C is set. State 0 sets the entity up and falls into state 1, which
   moves it along z by timer9D4, keeps rotation.y at angle2EC, clears bit 0x20 once valueA4 has run out and ends when y
   reaches 1000; state 2 counts alpha277 down to 0. Afterwards rotation.z is set from the slope between the position
   and the one at 0x25C. */
#include "game.h"

void fn_801A7E7C(GameEntity *, s32, s32, s32, s32, s32);
f32 fn_8019D6A4(void);
f32 fn_801B5A0C(f32);
int fn_80129E1C(GameEntity *, int, int);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void fn_800DD9A0(GameEntity *, const void *);

extern s32 lbl_802C738C[];
extern const u8 lbl_8021CB84[];

void fn_8009A538(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 delta;
    u8 state;

    fn_801A7E7C(entity, 0x10, 0x10, 0, 0x30, 0);
    entity->transform.rotation.x += fn_8019D6A4() + 1.3089969f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }
    if (!(entity->flags7A8 & 0x20)) {
        entity->value7EC -= entity->timer9D8 * step;
        if (entity->value7EC < -22.0f) {
            entity->value7EC = -22.0f;
        }
        entity->transform.position.y += entity->value7EC * step;
        if ((entity->flags8C & 0x2000) && entity->transform.position.y <= entity->referenceY) {
            entity->value260 = entity->referenceY;
            entity->transform.position.y = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
    }

    state = entity->state92;
    switch (state) {
    case 0:
        entity->flags8C |= 0x40000;
        if (entity->state94 == 150) {
            fn_80129E1C(entity, 2, 0);
        }
        entity->timer9D8 = -1.6f - fn_8019D6A4();
        entity->value78 = 0.4f;
        entity->value7C = 0.4f;
        entity->scale80 = 0.4f;
        entity->valueA4 = fn_8019D6A4() * 10.0f;
        entity->value7EC = fn_8019D6A4() * 0.3f;
        entity->flags7A8 |= 0x20;
        entity->state92++;
        /* fall through */
    case 1:
        entity->value78 = entity->value78 < 1.0f ? entity->value78 + step * 0.1f : 1.0f;
        entity->value7C = entity->value7C < 1.0f ? entity->value7C + step * 0.1f : 1.0f;
        entity->scale80 = entity->scale80 < 1.0f ? entity->scale80 + step * 0.1f : 1.0f;
        entity->transform.position.z += (entity->timer9D4 + fn_8019D6A4() * 4.0f) * step;
        entity->transform.rotation.y = entity->angle2EC;
        entity->value796 = 0;
        if (lbl_802C738C[0] <= 0) {
            fn_800DD9A0(entity, lbl_8021CB84);
        }
        entity->valueA4 -= step;
        if (entity->valueA4 < 0.0f) {
            entity->flags7A8 &= ~0x20;
        }
        if (entity->transform.position.y >= 1000.0f) {
            entity->flags7A8 |= 0x20;
            entity->flags8C &= ~0x2000;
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
