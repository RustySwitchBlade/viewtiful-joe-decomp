#include "game.h"

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x78];
    f32 value78;
    f32 value7C;
    f32 value80;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 state90;
    u8 pad91[0x94 - 0x91];
    u8 kind94;
    u8 pad95[0x9E - 0x95];
    s16 value9E;
    u8 padA0[0x178 - 0xA0];
    u32 flags178;
    u8 pad17C[0x250 - 0x17C];
    u8 link250[0x277 - 0x250];
    u8 alpha277;
    u8 pad278[0x2D0 - 0x278];
    s32 value2D0;
    u8 pad2D4[0x790 - 0x2D4];
    s32 flags790;
    u8 group794;
    u8 pad795[0x808 - 0x795];
    struct Actor *part808;
    struct Actor *part80C;
    struct Actor *part810;
    struct Actor *part814;
    struct Actor *part818;
    struct Actor *part81C;
    struct Actor *part820;
} Actor;

void fn_801A8ABC(Actor *entity, GameVec3 *vector324, GameVec3 *vector330);
Actor *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z, f32 w, s32 f, u8 group);
void fn_800EA618(void *link, Actor *entity, s32 mode);
void fn_8019C7CC(Actor *entity);

/* First entry of the state table lbl_802260D0: creates the linked objects for an entity of kind 0xD8 (four) or of
   another kind (five) and advances state90. If one is missing, passes all of them and the entity to fn_8019C7CC. */
void fn_800F56A0(Actor *entity) {
    GameVec3 vector324;
    GameVec3 vector330;
    Actor *first;
    Actor *second;
    Actor *part;

    entity->flags8C |= 0x10;
    entity->alpha277 = 0xE0;
    vector324.x = 0.0f;
    vector324.y = 0.0f;
    vector324.z = 0.0f;
    vector330.x = 300.0f;
    vector330.y = 1200.0f;
    vector330.z = 300.0f;
    fn_801A8ABC(entity, &vector324, &vector330);

    if (entity->kind94 == 0xD8) {
        entity->value9E = 3;
        first = fn_800F47C8(-1, 7, 0xD7, 1, entity->value2D0, 0.0f, 0.0f, 0.0f, 0.0f, entity->flags790, entity->group794);
        entity->part808 = first;
        if (first != NULL) {
            fn_800EA618(first->link250, entity, 0);
            first->flags8C |= 0x10;
            first->alpha277 = entity->alpha277;
            first->flags178 |= 0x10;
            first->value78 = entity->value78;
            first->value7C = entity->value7C;
            first->value80 = entity->value80;
        }
        second = fn_800F47C8(-1, 7, 0xD8, 1, entity->value2D0, 0.0f, 0.0f, -600.0f, 0.0f, entity->flags790, entity->group794);
        entity->part80C = second;
        if (second != NULL) {
            fn_800EA618(second->link250, entity, 0);
            second->flags8C |= 0x10;
            second->alpha277 = entity->alpha277;
            second->flags178 |= 0x10;
            second->value78 = entity->value78;
            second->value7C = entity->value7C;
            second->value80 = entity->value80;
        }
        part = fn_800F47C8(-1, 7, 0xD8, 1, entity->value2D0, 0.0f, 0.0f, -1200.0f, 0.0f, entity->flags790, entity->group794);
        entity->part810 = part;
        if (part != NULL) {
            fn_800EA618(part->link250, entity, 0);
            part->flags8C |= 0x10;
            part->alpha277 = entity->alpha277;
            part->flags178 |= 0x10;
            part->value78 = entity->value78;
            part->value7C = entity->value7C;
            part->value80 = entity->value80;
        }
        part = fn_800F47C8(-1, 7, 0xD8, 1, entity->value2D0, 0.0f, 0.0f, -1800.0f, 0.0f, entity->flags790, entity->group794);
        entity->part814 = part;
        if (part != NULL) {
            fn_800EA618(part->link250, entity, 0);
            part->flags8C |= 0x10;
            part->alpha277 = entity->alpha277;
            part->flags178 |= 0x10;
            part->value78 = entity->value78;
            part->value7C = entity->value7C;
            part->value80 = entity->value80;
        }
        if (entity->part808 == NULL || entity->part80C == NULL || entity->part810 == NULL || entity->part814 == NULL) {
            fn_8019C7CC(entity->part808);
            fn_8019C7CC(entity->part80C);
            fn_8019C7CC(entity->part810);
            fn_8019C7CC(entity->part814);
            fn_8019C7CC(entity);
        }
    } else {
        entity->value9E = 1;
        first = fn_800F47C8(-1, 7, 0x1E, 1, entity->value2D0, 0.0f, 0.0f, 0.0f, 0.0f, entity->flags790, entity->group794);
        entity->part808 = first;
        if (first != NULL) {
            fn_800EA618(first->link250, entity, 0);
            first->flags8C |= 0x10;
            first->alpha277 = entity->alpha277;
            first->flags178 |= 0x10;
        }
        second = fn_800F47C8(-1, 7, 0xB9, 1, entity->value2D0, 0.0f, 0.0f, -600.0f, 0.0f, entity->flags790, entity->group794);
        entity->part80C = second;
        if (second != NULL) {
            fn_800EA618(second->link250, entity, 0);
            second->flags8C |= 0x10;
            second->alpha277 = entity->alpha277;
            second->flags178 |= 0x10;
        }
        part = fn_800F47C8(-1, 7, 0xD0, 1, entity->value2D0, 0.0f, 0.0f, 0.0f, 0.0f, entity->flags790, entity->group794);
        entity->part818 = part;
        if (part != NULL) {
            fn_800EA618(part->link250, first, 0);
            part->flags178 |= 0x800;
            part->flags8C |= 0x10;
            part->alpha277 = entity->alpha277;
            part->flags178 |= 0x10;
        }
        part = fn_800F47C8(-1, 7, 0xCF, 1, entity->value2D0, 0.0f, 0.0f, 0.0f, 0.0f, entity->flags790, entity->group794);
        entity->part81C = part;
        if (part != NULL) {
            fn_800EA618(part->link250, second, 0);
            part->flags178 |= 0x800;
            part->flags8C |= 0x10;
            part->alpha277 = entity->alpha277;
            part->flags178 |= 0x10;
        }
        part = fn_800F47C8(-1, 7, 0xCF, 1, entity->value2D0, 0.0f, 0.0f, 0.0f, 0.0f, entity->flags790, entity->group794);
        entity->part820 = part;
        if (part != NULL) {
            fn_800EA618(part->link250, entity, 0);
            part->flags178 |= 0x800;
            part->flags8C |= 0x10;
            part->alpha277 = entity->alpha277;
            part->flags178 |= 0x10;
        }
        if (entity->part808 == NULL || entity->part80C == NULL || entity->part818 == NULL || entity->part81C == NULL || entity->part820 == NULL) {
            fn_8019C7CC(entity->part808);
            fn_8019C7CC(entity->part80C);
            fn_8019C7CC(entity->part818);
            fn_8019C7CC(entity->part81C);
            fn_8019C7CC(entity->part820);
            fn_8019C7CC(entity);
        }
    }
    entity->state90++;
}
