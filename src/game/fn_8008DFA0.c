#include "game.h"

void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
GameWorldObject *fn_800A1FE0(GameEntity *entity, GameVec3 *position);
s32 fn_800A1DF8(GameEntity *entity, GameWorldObject *object, s32 a);
s32 fn_80129D10(s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_8019BF80(s32);
void fn_800A1198(GameEntity *);

/* state92 0 places the entity relative to the one at 0x250, if any. With state93 set it then stores the result of
   fn_800A1FE0 in objectFE4 and goes on to state92 1; otherwise it calls fn_800C513C at vector19C and fn_800A1198 and
   sets bit 0x80000000 of flags7A8. state92 1 sets that bit once fn_800A1DF8 returns nonzero for objectFE4. */
void fn_8008DFA0(GameEntity *e) {
    GameEntity *owner;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x9000;
        e->flags8C &= ~4;
        owner = (GameEntity *)e->unk250;
        if (owner != NULL) {
            GameMatrix m;

            e->flags8C |= 0x40000;
            e->group794 = owner->group794;
            e->transform.rotation.y = owner->transform.rotation.y;
            e->transform.position.y = 100.0f;
            e->transform.position.z = 40.0f;
            fn_800F89C4(m, owner->transform.rotation);
            PSMTXMultVec(m, &e->transform.position, &e->transform.position);
            PSVECAdd(&e->transform.position, &owner->transform.position, &e->transform.position);
            e->value25C = owner->transform.position.x;
            e->value260 = owner->transform.position.y;
            e->value264 = owner->transform.position.z;
            fn_800EA618(&e->unk250, NULL, 0);
            e->limit2E0 = owner->limit2E0;
            e->referenceY = owner->referenceY;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->state93 = 1;
        }
        if (e->state93) {
            e->objectFE4 = fn_800A1FE0(e, NULL);
            if (e->objectFE4 == NULL) {
                e->flags7A8 |= 0x80000000;
            }
            fn_80129D10(0, 0xB3);
            e->value796 = 0;
            e->valueA4 = 0.0f;
            e->state92++;
        } else {
            object = fn_800C513C(0x126, 1, &e->vector19C);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.1f;
            }
            e->flags8C &= ~0x9000;
            e->flags7A8 |= 0x80000000;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            fn_800A1198(e);
        }
        break;
    case 1:
        if (fn_800A1DF8(e, e->objectFE4, 2) != 0) {
            e->objectFE4 = NULL;
            e->flags7A8 |= 0x80000000;
        }
        break;
    }
}
