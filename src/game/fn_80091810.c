#include "game.h"
typedef f32 Mtx34[3][4];
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800EA618(void *a, int b, int c);
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
int fn_800E36CC(void *object);
void fn_800E9668(GameTransform *transform, const GameVec3 *offset);
void fn_800FE8C0(GameEntity *e, int a, int b);
int fn_80129D10(int a, int b);

/* State handler: starts three animations in turn (state92 0-5); the second one lasts until bit 0x200 of flagsA8C is set.
   After the third, and whenever the entity linked at 0x250 is missing or isn't kind 1, state 0x1F, it takes its
   placement from the linked entity, if any, and changes state with fn_800FE8C0. */
void fn_80091810(GameEntity *e) {
    GameEntity *owner = (GameEntity *)e->unk250;
    Mtx34 m;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, 0, 0x10, 0);
        e->flags8C |= 0x800000;
        e->timerB0 = 240.0f;
        e->state92++;
    case 1:
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            fn_800E36CC(e);
            fn_800E9668(&e->transform, &e->offset268);
            fn_800E36CC(e);
            fn_800E9668(&e->transform, &e->offset268);
        }
        if (fn_800E36CC(e)) {
            e->state92++;
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    case 2:
        fn_800E348C(e, 2, 0, 0x11, 0);
        e->state92++;
    case 3:
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            fn_800E36CC(e);
            fn_800E9668(&e->transform, &e->offset268);
            fn_800E36CC(e);
            fn_800E9668(&e->transform, &e->offset268);
        }
        fn_800E36CC(e);
        fn_800E9668(&e->transform, &e->offset268);
        if (lbl_803381B0->flagsA8C & 0x200) {
            e->state92++;
        }
        break;
    case 4:
        fn_800E348C(e, 3, 0, 0x10, 0);
        e->state92++;
    case 5:
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            fn_800E36CC(e);
            fn_800E9668(&e->transform, &e->offset268);
            fn_800E36CC(e);
            fn_800E9668(&e->transform, &e->offset268);
        }
        if (fn_800E36CC(e)) {
            if (e->unk250 != 0) {
                e->flags8C |= 0x40000;
                e->group794 = owner->group794;
                e->transform.rotation.y = owner->transform.rotation.y;
                fn_800F89C4(m, owner->transform.rotation);
                PSMTXMultVec(m, &e->transform.position, &e->transform.position);
                PSVECAdd(&e->transform.position, &owner->transform.position, &e->transform.position);
                e->flags8C |= 0x1000;
                e->value25C = owner->transform.position.x;
                e->value260 = owner->transform.position.y;
                e->value264 = owner->transform.position.z;
                fn_800EA618(&e->unk250, 0, 0);
                e->limit2E0 = owner->limit2E0;
                e->referenceY = owner->referenceY;
            }
            e->flags8C &= ~0x800000;
            fn_80129D10(0, 0x13);
            fn_80129D10(0, 0x1F);
            fn_800FE8C0(e, 1, 1);
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    }
    if (owner == 0 || owner->kind90 != 1 || owner->state91 != 0x1F) {
        e->flags7A8 |= 1;
        e->flags8C |= 0x9000;
        e->flags7A8 &= ~0x10;
        if (e->unk250 != 0) {
            e->flags8C |= 0x40000;
            e->group794 = owner->group794;
            e->transform.rotation.y = owner->transform.rotation.y;
            fn_800F89C4(m, owner->transform.rotation);
            PSMTXMultVec(m, &e->transform.position, &e->transform.position);
            PSVECAdd(&e->transform.position, &owner->transform.position, &e->transform.position);
            e->flags8C |= 0x1000;
            e->value25C = owner->transform.position.x;
            e->value260 = owner->transform.position.y;
            e->value264 = owner->transform.position.z;
            fn_800EA618(&e->unk250, 0, 0);
            e->limit2E0 = owner->limit2E0;
            e->referenceY = owner->referenceY;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_800FE8C0(e, 3, 1);
        } else {
            fn_800FE8C0(e, 3, 0);
        }
    }
}
