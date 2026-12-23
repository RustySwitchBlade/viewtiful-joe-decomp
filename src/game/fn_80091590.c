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

/* State handler: starts an animation; when it ends, takes the placement of the entity linked at 0x250, if any, and changes
   state with fn_800FE8C0. If the linked entity is missing or its kind is 2 or 3, it takes the placement the same way and
   changes to state 3 instead. */
void fn_80091590(GameEntity *e) {
    GameEntity *owner = (GameEntity *)e->unk250;
    Mtx34 m;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 0x11, 0);
        e->timerB0 = 240.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e)) {
            GameEntity *linked = (GameEntity *)e->unk250;
            if (linked != NULL) {
                Mtx34 linkedMatrix;
                e->flags8C |= 0x40000;
                e->group794 = linked->group794;
                e->transform.rotation.y = linked->transform.rotation.y;
                fn_800F89C4(linkedMatrix, linked->transform.rotation);
                PSMTXMultVec(linkedMatrix, &e->transform.position, &e->transform.position);
                PSVECAdd(&e->transform.position, &linked->transform.position, &e->transform.position);
                e->flags8C |= 0x1000;
                e->value25C = owner->transform.position.x;
                e->value260 = owner->transform.position.y;
                e->value264 = owner->transform.position.z;
                fn_800EA618(&e->unk250, 0, 0);
                e->limit2E0 = linked->limit2E0;
                e->referenceY = linked->referenceY;
            }
            fn_800FE8C0(e, 1, 1);
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (owner == NULL || owner->kind90 == 2 || owner->kind90 == 3) {
            e->flags7A8 |= 1;
            e->flags8C |= 0x8000;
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
        break;
    }
}
