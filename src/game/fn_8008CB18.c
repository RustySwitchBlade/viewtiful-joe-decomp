#include "game.h"

f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, const GameVec3 *in, GameVec3 *out);
void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);

extern u8 lbl_8021BDFC[];

/* State handler: moves the entity along its facing for a random time while it falls, then along target7B8 (used as
 * angles) while its scale grows to value7C4-value7CC. */
void fn_8008CB18(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->flags7A8 |= 0x10;
        switch (entity->state95) {
        case 0:
            entity->speed7F0 = 0.0f;
            entity->valueA4 = fn_8019D704() * 5.0f + 38.0f;
            break;
        case 1:
            entity->speed7F0 = 0.0f;
            entity->valueA4 = fn_8019D704() * 5.0f + 88.0f;
            break;
        case 2:
            entity->speed7F0 = fn_8019D704() * 5.0f + 16.0f;
            entity->valueA4 = fn_8019D704() * 5.0f + 68.0f;
            break;
        case 3:
            entity->speed7F0 = -(fn_8019D704() * 5.0f + 16.0f);
            entity->valueA4 = fn_8019D704() * 5.0f + 68.0f;
            break;
        default:
            entity->valueA4 = fn_8019D704() * 5.0f + 38.0f;
            break;
        }
        entity->state92++;
    case 1:
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            entity->value7EC -= step * 1.8f;
            if (entity->value7EC < -14.0f) {
                entity->value7EC = -14.0f;
            }
            entity->transform.position.y += entity->value7EC * step;
        }
        fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        entity->target7B8.x = 0.0f;
        entity->target7B8.y = -(fn_8019D6A4() * 2.5f) * 100.0f * 0.5f;
        entity->target7B8.z = fn_8019D704() * 2.5f * 100.0f * 0.5f;
        entity->valueA4 = 172.0f;
        entity->valueA8 = fn_8019D6A4() * 20.0f * 0.5f + 22.0f;
        entity->speed7F0 = 0.0f;
        entity->state92++;
    case 3:
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            GameMatrix m;
            GameVec3 delta;

            delta.x = 0.0f;
            delta.y = 0.0f;
            delta.z = entity->valueA8;
            entity->valueA8 -= step;
            if (entity->valueA8 <= 0.0f) {
                entity->valueA8 = 0.0f;
            }
            fn_800F89C4(m, entity->target7B8);
            PSMTXMultVec(m, &delta, &delta);
            entity->transform.position.x += delta.x * step;
            entity->transform.position.y += delta.y * step;
            entity->transform.position.z += delta.z * step;
        }
        entity->value78 += 0.05f;
        if (entity->value78 > entity->value7C4) {
            entity->value78 = entity->value7C4;
        }
        entity->value7C += 0.05f;
        if (entity->value7C > entity->value7C8) {
            entity->value7C = entity->value7C8;
        }
        entity->scale80 += 0.05f;
        if (entity->scale80 > entity->value7CC) {
            entity->scale80 = entity->value7CC;
        }
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f || entity->valueA8 <= 0.0f) {
            fn_800DD9A0(entity, lbl_8021BDFC);
            entity->value78 = entity->value7C4;
            entity->value7C = entity->value7C8;
            entity->scale80 = entity->value7CC;
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }

    if ((entity->flags2FC & 0xFF000000) != 0x7F000000) {
        f32 ground = entity->referenceY + 35.0f;

        if (entity->transform.position.y < ground) {
            entity->value260 = ground;
            entity->transform.position.y = ground;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->state7E7 = 0;
        }
    }
}
