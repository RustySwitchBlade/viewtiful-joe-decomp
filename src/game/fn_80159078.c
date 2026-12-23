#include "game.h"
#include "game_entity.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x9C - 0x91];
    s16 index9C;
    s16 handle9E;
} Ctl;

/* The object Game points to at 0x1DDC. */
typedef struct {
    u8 pad0[0x4];
    GameVec3 position4;
    u8 pad10[0x28 - 0x10];
    u8 link28[4];
} Object1DDC;

/* The words of Game this file touches, by offset. */
typedef struct {
    u8 pad0[0x1DDC];
    Object1DDC *object1DDC;
    u8 pad1DE0[0x5248C - 0x1DE0];
    f32 value5248C;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800EA618(void *, GameEntity *, s32);

/* Creates four entities with fn_800F47C8, links the first three and the object at 0x1DDC to the last with
 * fn_800EA618, and places that object at y -1010. */
void fn_80159078(Ctl *e)
{
    GameVec3 position = { 0.0f, -1010.0f, 0.0f };
    Object1DDC *object = GW->object1DDC;
    GameEntity *a;
    GameEntity *b;
    GameEntity *c;
    GameEntity *d;

    object->position4 = position;
    a = fn_800F47C8(-1, 0x47, 0x36, 0, 0xFF, 0.0f, 1200.0f, 0.0f, -100.0f, 0x202, 0);
    b = fn_800F47C8(-1, 0x47, 0x9C, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    c = fn_800F47C8(-1, 0x47, 0x9D, 0, 0xFF, 0.0f, -100.0f, 0.0f, 1200.0f, 0x202, 0);
    d = fn_800F47C8(-1, 0x47, 0x2F, 0, 0xFF, 0.0f, 800.0f, 0.0f, 1000.0f, 0x202, 0);
    if (d != NULL) {
        if (a != NULL) {
            fn_800EA618(&a->unk250, d, 0);
        }
        if (b != NULL) {
            fn_800EA618(&b->unk250, d, 0);
        }
        if (c != NULL) {
            fn_800EA618(&c->unk250, d, 0);
        }
        fn_800EA618(object->link28, d, 0);
        e->index9C = d->flags98;
    }
    GW->value5248C = 8.0f;
    e->handle9E = -1;
    e->state90 = 1;
}
