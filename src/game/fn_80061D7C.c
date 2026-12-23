#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

void fn_800A3E34(GameEntity *, s32, s32, s32, s32, s32);
void fn_800A3118(GameEntity *);
void fn_800DDA94(GameEntity *, void *, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800EA618(void *, GameEntity *, s32);
void fn_8019D93C(GameEntity *);

extern u8 lbl_80218494[];
extern u8 lbl_802184CC[];

/* Sets the entity's flags and two tables, then creates seven child entities (the set of ids
   depends on state94) and links each to the entity or to an earlier child. flags7A8 is marked if
   any child but link1078 is missing. */
void fn_80061D7C(GameEntity *e) {
    s32 ids[2][7] = {
        {0x64, 0x65, 0x66, 0x69, 0x57, 0x67, 0x68},
        {0x64, 0x65, 0xD2, 0xD5, 0x57, 0xD3, 0xD4},
    };
    GameEntity *child;
    GameEntity *parent1068;
    GameEntity *parent106C;
    s32 set = 1;

    if (e->state94 == 0x17) {
        set = 0;
    }
    fn_800A3E34(e, 0xBB8, 8, 1, 0x5DC, 0xA);
    if (!(GAME->modeC8C == 6 && GAME->padC8D[0] == 0)) {
        fn_800A3118(e);
    }
    e->flags8C = (e->flags8C & ~0x300) | 0x20018000;
    *(u32 *)((u8 *)e + 0x5E4) |= 0x80;
    fn_800DDA94(e, lbl_80218494, 1);
    e->flags8C |= 0x1000;
    fn_800DDA94(e, lbl_802184CC, 1);

    child = fn_8009F3C4(-1, 0x407, ids[set][0], 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->owner1060 = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, e, 0);
        child->flags178 |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, ids[set][1], 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->child1064 = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, e, 0);
        child->flags178 |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, ids[set][2], 0, 0xFF, 0.0f, 0.0f, 102.0f, 19.9f, 0x202, 0xFF, 0);
    parent1068 = child;
    e->owner1068 = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, e, 0);
        child->flags178 |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, ids[set][3], 0, 0xFF, 0.0f, 0.0f, 66.600006f, -87.200005f, 0x202, 0xFF, 0);
    e->link1074 = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, parent1068, 0);
        child->flags178 |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, ids[set][4], 0, 0xFF, 0.0f, -32.0f, 59.6f, 23.0f, 0x202, 0xFF, 0);
    e->link1078 = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, parent1068, 0);
        child->flags178 |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, ids[set][5], 0, 0xFF, 0.0f, 0.0f, 28.0f, 77.6f, 0x202, 0xFF, 0);
    parent106C = child;
    e->link106C = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, parent1068, 0);
        child->flags178 |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, ids[set][6], 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->link1070 = child;
    if (child != NULL) {
        fn_800EA618(&child->unk250, parent106C, 0);
        child->flags178 |= 0x20000;
    }
    if (e->owner1060 == NULL || e->child1064 == NULL || e->owner1068 == NULL || e->link106C == NULL ||
        e->link1070 == NULL || e->link1074 == NULL) {
        e->flags7A8 |= 0x80000000;
    }
    e->mode9B4 = -1;
    e->kind90++;
    fn_8019D93C(e);
}
