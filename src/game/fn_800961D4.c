#include "game.h"
#include "game_entity.h"

GameWorldObject *fn_800A0D00(GameEntity *owner, const GameVec3 *position, f32 scale, s32 arg3);
void fn_80097204(GameEntity *);
void fn_800A3E34(GameEntity *, s32, s32, s32, s32, s32);
void fn_800DDA94(GameEntity *, void *, s32);
void fn_800EA618(void *, GameEntity *, int);
GameEntity *fn_800F47C8(int, int, int, int, int, f32, f32, f32, f32, int, int);
void fn_800FE8C0(GameEntity *, int, int);
void fn_8019D93C(GameEntity *);

/* The four bytes at 0xC8C of the game object, read here as one word. */
typedef struct {
    u8 pad0[0xC8C];
    u32 valueC8C;
} GameC8C;

extern u8 lbl_8021C670[];
extern void (*lbl_8021C6C4[])(GameEntity *);

/* Sets the flags, creates the entities at 0x1060..0x1068 and, when the upper half of valueC8C is 0, the
   world object at 0xFE0. */
void fn_800961D4(GameEntity *e) {
    fn_800A3E34(e, 30000, 1, 0, 0, 0);
    e->flags178 |= 0x2000;
    e->flags8C &= ~0x700;
    e->flags8C &= ~0x3000;
    e->flags8C |= 0x10920000;
    e->owner1060 = fn_800F47C8(-1, 7, 0xBE, 0, 0xFF, 0.0f, -28.4f, 78.4f, -59.6f, 0x202, 0);
    if (e->owner1060 != NULL) {
        fn_800EA618((u8 *)e->owner1060 + 0x250, e, 0);
    }
    e->child1064 = fn_800F47C8(-1, 7, 0xBE, 0, 0xFF, 0.0f, -28.4f, 78.4f, 0.0f, 0x202, 0);
    if (e->child1064 != NULL) {
        fn_800EA618((u8 *)e->child1064 + 0x250, e, 0);
    }
    e->owner1068 = fn_800F47C8(-1, 7, 0xBE, 0, 0xFF, 0.0f, -28.4f, 78.4f, 59.6f, 0x202, 0);
    if (e->owner1068 != NULL) {
        fn_800EA618((u8 *)e->owner1068 + 0x250, e, 0);
    }
    if (e->owner1060 == NULL || e->child1064 == NULL || e->owner1068 == NULL) {
        e->flags7A8 |= 0x80000000;
    }
    e->flagsA14 |= 0x50000000;
    fn_800FE8C0(e, 1, 0);
    if ((((GameC8C *)lbl_803381B0)->valueC8C & 0xFFFF0000) == 0) {
        GameVec3 position;

        position.x = 0.0f;
        position.y = 250.0f;
        position.z = 0.0f;
        e->objectFE0 = fn_800A0D00(e, &position, 2.0f, 0);
        if (e->objectFE0 != NULL) {
            e->objectFE0->flagsD0 |= 0x1000;
        }
        e->mode9B4 = 0;
    }
    if ((((GameC8C *)lbl_803381B0)->valueC8C & 0xFFFF0000) == 0x06030000) {
        e->flagsA14 |= 0x00200000;
    }
    fn_8019D93C(e);
}

/* Runs the handler for state91, then updates flag 0x1000 of objectFE0. */
void fn_80096408(GameEntity *e) {
    if (e->flagsA14 & 0x04000000) {
        e->flagsA14 &= ~0x04000000;
        fn_800FE8C0(e, 1, 4);
    }
    lbl_8021C6C4[e->state91](e);
    if (e->flagsA14 & 0x08000000) {
        if (lbl_803381B0->frameCount % 5 == 0) {
            fn_80097204(e);
        }
        fn_800DDA94(e, lbl_8021C670, 1);
    } else {
        e->transform.rotation.x = 0.0f;
    }
    if ((((GameC8C *)lbl_803381B0)->valueC8C & 0xFFFF0000) == 0) {
        GameWorldObject *object = e->objectFE0;

        if (object != NULL) {
            if (e->mode9B4 > 1 && !(e->flagsA14 & 0x00800000) && !(lbl_803381B0->flagsAA4 & 0x40000000)) {
                object->flagsD0 &= ~0x1000;
            } else {
                object->flagsD0 |= 0x1000;
            }
        }
    }
    fn_8019D93C(e);
}
