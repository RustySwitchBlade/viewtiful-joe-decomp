#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU
#define SPAWN_COUNT(p) (*((u8 *)(p) + 0x28A6)) /* player only */

void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
u32 fn_8019D630(void);
void fn_80060094(GameEntity *);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800A2080(GameEntity *, GameVec3 *);
void fn_800A3B84(GameEntity *);
void fn_800EA618(void *, GameEntity *, int);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8D8(GameEntity *, int, int, int, int);

/* State 0 turns the position from the player's space into world space and picks a side and speeds;
   state 1 moves the entity and turns rotation.x until flag 0x20 is set or it is near its reference height */
void fn_8005FCF0(GameEntity *e) {
    GameMatrix m;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        e->value7EC -= step * 1.2f;
        if (e->value7EC < -22.0f) {
            e->value7EC = -22.0f;
        }
        e->transform.position.y += e->value7EC * step;
    }
    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_80060094(e);
        }
        fn_800A3B84(e);
        e->flags8C |= 0x40000;
        e->group794 = player->group794;
        fn_800EA618(&e->unk250, NULL, 0);
        fn_800F89C4(m, player->transform.rotation);
        PSMTXMultVec(m, &e->transform.position, &e->transform.position);
        PSVECAdd(&e->transform.position, &player->transform.position, &e->transform.position);
        e->flags8C &= ~0x8000;
        e->state830 = 0;
        e->flags7A8 |= 0x10;
        if (fn_8019D630() & 1) {
            e->target820.z = -30000.0f;
        } else {
            e->target820.z = 30000.0f;
        }
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state7E7 = 2;
        e->value7EC = 13.0f;
        e->speed7F0 = -3.2f;
        if (fn_8019D630() & 1) {
            e->value7EC *= 0.9f;
        }
        if (fn_8019D630() & 4) {
            e->speed7F0 *= 1.3f;
        }
        e->flags7E8 = 0x80000100;
        e->state2C0 = 0;
        if (e->state93 != 0) {
            fn_800A2080(e, NULL);
        }
        if (SPAWN_COUNT(player) != 0) {
            SPAWN_COUNT(player)--;
        }
        e->state92++;
        /* fallthrough */
    case 1:
        e->transform.rotation.x += 0.38f;
        WRAP(e->transform.rotation.x);
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        e->value7EC -= step * 1.2f;
        e->transform.position.y += e->value7EC * step;
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->flags174 & 0x20) {
            fn_800FE8D8(e, 3, 0, 0, e->state93);
        } else if (e->transform.position.y < e->referenceY + 35.0f && e->state7E7 == 0) {
            fn_800FE8D8(e, 3, 0, 0, e->state93);
        }
        break;
    }
}

void fn_80060088(void) {
}

void fn_8006008C(void) {
}

void fn_80060090(void) {
}

/* Creates object 0x105 for the entity if it has none yet */
void fn_80060094(GameEntity *e) {
    if (e->links834[0] == NULL) {
        GameWorldObject *object = fn_800C503C(0x105, 3, e->value84, 0);

        e->links834[0] = (GameEntity *)object;
        if (object != NULL) {
            object->position90.z = 2.5f;
        }
    }
}
