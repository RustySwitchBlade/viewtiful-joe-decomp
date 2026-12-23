#include "game.h"

typedef struct Node {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} Node;

typedef struct Actor {
    u8 pad0[0x78];
    f32 value78;
    u8 pad7C[0x84 - 0x7C];
    Node *node84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0x97 - 0x95];
    u8 state97;
    u8 pad98[0x9E - 0x98];
    s16 value9E;
    u8 padA0[0xA4 - 0xA0];
    f32 valueA4;
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    u8 padB4[0x178 - 0xB4];
    u32 flags178;
    u8 pad17C[0x19C - 0x17C];
    GameVec3 vector19C;
    u8 pad1A8[0x277 - 0x1A8];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    GameMatrix matrix27C;
    u8 pad2AC[0x795 - 0x2AC];
    s8 group795;
    u8 pad796[0x808 - 0x796];
    struct Actor *links808[7];
    u8 pad824[0x848 - 0x824];
    s32 sound848;
    s32 sound84C;
} Actor;

f32 fn_800E90EC(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32);
void fn_8018D940(GameEntity *, s32, s32);
void fn_8018D9FC(GameEntity *, s32, s32);
void fn_8012A688(s32 *handle, s32 id, Actor *entity, s32, s32);
s32 fn_80126AC0(u16 group, s32 id);
void fn_8012A7CC(s32 *handle, GameVec3 *position, s32 volume, s16 pan);
void PSMTXTrans(GameMatrix m, f32 x, f32 y, f32 z);
Node *fn_8019D610(Node *node, s32 index);
void fn_8018F10C(s16 id, GameVec3 *position, u8 alpha, s32, s32, f32, f32);

/*
 * Updates an entity with seven linked entities: copies flag 4 to the links; in state94 0xD8 calls fn_8018D9FC or
 * fn_8018D940 on listed entities in range whose state97 is 3 or 1; updates two sound handles; writes translation
 * matrices from valueA4 and valueAC; and, while flag 0x80 is clear, calls fn_8018F10C twice each time valueA8
 * passes 10.
 */
void fn_800F5C88(Actor *entity)
{
    GameEntity *targets[256];
    GameVec3 position;
    f32 frame = lbl_803381B0->value52484;
    s16 effects[4][3] = {
        { 0x8236, 0x8237, 0x8238 },
        { 0x82E5, 0x82E6, 0x82E7 },
        { 0x8255, 0x8254, 0 },
        { 0x8250, 0x8246, 0 },
    };
    Actor *a = entity->links808[0];
    Actor *b = entity->links808[1];
    Actor *c = entity->links808[2];
    Actor *d = entity->links808[3];
    Actor *e = entity->links808[4];
    Actor *f = entity->links808[5];
    Actor *g = entity->links808[6];
    s16 i;
    int count;

    if (entity->flags8C & 4) {
        if (a) a->flags8C |= 4;
        if (b) b->flags8C |= 4;
        if (c) c->flags8C |= 4;
        if (d) d->flags8C |= 4;
        if (e) e->flags8C |= 4;
        if (f) f->flags8C |= 4;
        if (g) g->flags8C |= 4;
    } else {
        if (a) a->flags8C &= ~4;
        if (b) b->flags8C &= ~4;
        if (c) c->flags8C &= ~4;
        if (d) d->flags8C &= ~4;
        if (e) e->flags8C &= ~4;
        if (f) f->flags8C &= ~4;
        if (g) g->flags8C &= ~4;
    }

    if (entity->state94 == 0xD8) {
        count = fn_800EA708(targets, 0x22003, 0x20100080);
        for (i = 0; i < count; i++) {
            GameEntity *target = targets[i];

            if (target->state97 != 1 && target->state97 != 3) continue;
            if (target->vector19C.y > a->node84->positionA0.y + 30.0f) continue;
            if (sqrtf(fn_800E90EC(&entity->vector19C, &target->vector19C)) <= entity->value78 * 80.0f + 40.0f) {
                if (target->state97 == 3) {
                    fn_8018D9FC(target, 2, 0);
                } else {
                    fn_8018D940(target, 2, 0);
                }
            }
        }
    }

    fn_8012A688(&entity->sound848, 0, entity, 0, 0);
    fn_8012A7CC(&entity->sound848, &entity->vector19C, 0xA0, fn_80126AC0(entity->group795, 0));
    fn_8012A688(&entity->sound84C, 1, entity, 0, 0);
    fn_8012A7CC(&entity->sound84C, &entity->vector19C, 0xA0, fn_80126AC0(entity->group795, 1));

    entity->flags178 |= 0x10;
    entity->valueA4 += frame * 0.2f;
    if (entity->valueA4 > 1.0f) entity->valueA4 = 0.0f;
    if (entity) PSMTXTrans(entity->matrix27C, 1.0f, entity->valueA4, 1.0f);
    if (a) PSMTXTrans(a->matrix27C, 1.0f, -entity->valueA4, 1.0f);
    if (b) PSMTXTrans(b->matrix27C, 1.0f, entity->valueA4, 1.0f);
    if (c) PSMTXTrans(c->matrix27C, 1.0f, entity->valueA4, 1.0f);
    if (d) PSMTXTrans(d->matrix27C, 1.0f, entity->valueA4, 1.0f);
    entity->valueAC += frame * 0.1f;
    if (entity->valueAC > 1.0f) entity->valueAC = 0.0f;
    if (e) PSMTXTrans(e->matrix27C, 1.0f, -entity->valueAC, 1.0f);
    if (f) PSMTXTrans(f->matrix27C, 1.0f, entity->valueAC, 1.0f);
    if (g) PSMTXTrans(g->matrix27C, 1.0f, entity->valueAC, 1.0f);

    if (!(entity->flags8C & 0x80)) {
        entity->valueA8 += frame;
        if (entity->valueA8 > 10.0f) {
            Node *node;

            entity->valueA8 = 0.0f;
            node = fn_8019D610(entity->node84, 0);
            position = node->positionA0;
            position.y -= (entity->value78 - 1.0f) * 30.0f + 50.0f;
            fn_8018F10C(effects[entity->value9E][1], &position, entity->alpha277, 3, 10, entity->value78, 1.0f);
            position = node->positionA0;
            position.y = entity->valueB0 - ((entity->value78 - 1.0f) * 25.0f + 30.0f);
            fn_8018F10C(effects[entity->value9E][1], &position, entity->alpha277, 3, 10, entity->value78, 1.0f);
        }
    }
}
