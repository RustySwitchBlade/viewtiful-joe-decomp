#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

void fn_800A3E34(GameEntity *, s32, s32, s32, s32, s32);
void fn_800A3118(GameEntity *);
void fn_800DDA94(GameEntity *, void *, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800EA618(void *, GameEntity *, s32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_801A8D30(GameEntity *, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8019D93C(GameEntity *);

extern u8 lbl_80218898[];
extern u8 lbl_802188D0[];

/* Sets the entity's flags and passes two 0x38-byte records to fn_800DDA94, then, unless state94
   is 0x97, creates four child entities: the first two linked to the entity, the other two linked
   to those. flags7A8 is marked if any child is missing. */
void fn_80065FFC(GameEntity *e) {
    GameEntity *child;
    s32 flags = 0;
    s32 a;
    s32 b;

    if (e->state94 == 0x18) {
        b = 1000;
        a = 2000;
    } else {
        b = 1500;
        a = 3000;
    }
    e->flags8C |= 0x40;
    e->flags8C |= 0x20000000;
    if (e->flags8C & 0x40) {
        flags |= 0x40;
    }
    *(u32 *)((u8 *)e + 0x5E4) |= 0x80;
    fn_800A3E34(e, a, 8, 1, b, 0xA);
    if (!(GAME->modeC8C == 6 && GAME->padC8D[0] == 0) && e->state95 != 1) {
        fn_800A3118(e);
    }
    e->flags8C |= 0x18000;
    fn_800DDA94(e, lbl_80218898, 1);
    fn_800DDA94(e, lbl_802188D0, 1);
    *(u32 *)((u8 *)e + 0x5E4) |= 3;
    if (e->state94 != 0x97) {
        s32 childFlags = flags | 0x407;

        child = fn_8009F3C4(-1, childFlags, 0x6A, 0, 0xFF, 0.0f, 0.0f, 172.28f, 0.0f, 0x202, 0xFF, 0);
        e->owner1060 = child;
        if (child != NULL) {
            fn_800EA618(&child->unk250, e, 0);
            fn_800FE8D8(child, 1, 0, 0, 0);
        }
        child = fn_8009F3C4(-1, childFlags, 0x6B, 0, 0xFF, 0.0f, 2.394f, 156.429f, -325.02f, 0x202, 0xFF, 0);
        e->child1064 = child;
        if (child != NULL) {
            fn_800EA618(&child->unk250, e, 0);
            fn_800FE8D8(child, 1, 0, 0, 0);
        }
        child = fn_8009F3C4(-1, childFlags, 0x93, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->owner1068 = child;
        if (child != NULL) {
            fn_800EA618(&child->unk250, e->owner1060, 0);
            child->flags8C |= 0x10;
            child->alpha277 = 0;
        }
        child = fn_8009F3C4(-1, childFlags, 0x93, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->link106C = child;
        if (child != NULL) {
            fn_800EA618(&child->unk250, e->child1064, 0);
            child->transform.rotation.z = -1.5707964f;
            child->transform.position.x = 20.0f;
            child->value78 = 0.25f;
            child->value7C = 0.25f;
            child->scale80 = 0.25f;
            child->flags8C |= 0x10;
            child->alpha277 = 0;
        }
        if (e->owner1060 == NULL || e->child1064 == NULL || e->owner1068 == NULL || e->link106C == NULL) {
            e->flags7A8 |= 0x80000000;
        }
    } else {
        fn_800E348C(e, 0, 0, 0x80000040, 0);
    }
    e->value9DC = e->referenceY;
    fn_801A8D30(e, 2.0f);
    e->kind90++;
    if (e->state95 == 3) {
        fn_800FE8C0(e, 6, 3);
    }
    if (e->state95 == 4) {
        fn_800FE8C0(e, 6, 4);
    }
    fn_8019D93C(e);
}
