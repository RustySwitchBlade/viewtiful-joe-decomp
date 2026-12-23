#include "game.h"

#define GAME lbl_803381B0
#define VALUEC9(o) ((o)->padC8[1])

extern void (*lbl_8021BBAC[])(GameEntity *);
extern u8 lbl_8021BC28[];
extern u8 lbl_8021BC60[];

void fn_800A1780(GameEntity *, const GameVec3 *, f32);
s32 fn_800C3358(void *, s32);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800EA618(void *, GameEntity *, int);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
u32 fn_8019D630(void);

/* Sets an entity up by its state95: nonzero gives it two fn_800DD9A0 tables and an object 0x11F in objectFE4,
   and 2 also sets alpha277 and flags8C; then calls fn_800FE8C0. */
void fn_80089CA0(GameEntity *e) {
    GameWorldObject *object;

    if (e->state95 != 0) {
        fn_800DD9A0(e, lbl_8021BC28);
        fn_800DD9A0(e, lbl_8021BC60);
        fn_80129E1C(e, 0, 0);
        e->transform.rotation.x = -1.5707964f;
        object = fn_800C503C(0x11F, 0, e->value84, 0);
        if (object != NULL) {
            fn_800EA618(&object->unk258, e, 0);
            object->flags10C = 0x01040100;
            object->position.z = 40.0f;
            object->position90.z = 3.5f;
            object->valueD4 = 0xFFFF;
        }
        e->objectFE4 = object;
    } else {
        e->flags7A8 |= 0x10;
    }
    if (e->state95 == 2) {
        e->alpha277 = 100;
        e->flags8C = (e->flags8C & ~0x700) | 0x10;
    }
    e->value2CA = 2;
    fn_800FE8C0(e, 1, e->state95);
}

/* Runs the handler for state91. */
void fn_80089DB4(GameEntity *entity) {
    lbl_8021BBAC[entity->state91](entity);
}

/* State machine on state92: waits until the first two bytes of the linked entity's state word differ from the copy
   in value7D8 and value7D9, then counts alpha277 down and calls fn_800FE8C0 once it is below 8. */
void fn_80089DEC(GameEntity *e) {
    GameEntity *link = (GameEntity *)e->unk250;

    switch (e->state92) {
    case 0:
        if (e->value7D8 != link->kind90 || e->value7D9 != link->state91) {
            e->state92++;
        }
        break;
    case 1:
        e->state92++;
        e->flags8C = (e->flags8C & ~0x700) | 0x10;
        /* fall through */
    case 2:
        e->alpha277 -= 8;
        if (e->alpha277 < 8) {
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
}

/* Lowers value7EC and moves position.y by it, stopping 50 above referenceY, then runs the state machine
   on state92: two fn_800A1780 calls at a height picked by state93, a wait, the change to objectFE4, a wait,
   two fn_800F47C8 calls beside the entity, a wait, and alpha277 counted down before fn_800FE8C0. */
void fn_80089E98(GameEntity *e) {
    f32 step = GAME->value52484;

    if (!(GAME->flagsA80 & 0x2000)) {
        e->value7EC -= step * 1.8f;
        if (e->value7EC < -11.0f) {
            e->value7EC = -11.0f;
        }
        e->transform.position.y += e->value7EC * step;
    }
    if (e->transform.position.y < e->referenceY + 50.0f) {
        e->value260 = e->referenceY + 50.0f;
        e->transform.position.y = e->referenceY + 50.0f;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->state7E7 = 0;
    }
    switch (e->state92) {
    case 0:
        if (e->transform.position.y <= e->referenceY + 50.0f) {
            e->state92++;
        }
        break;
    case 1: {
        GameVec3 offset;

        e->state93 = fn_8019D630() & 1;
        offset.x = 0.0f;
        if (e->state93) {
            offset.y = 50.0f;
        } else {
            offset.y = -20.0f;
        }
        offset.z = 100.0f;
        fn_800A1780(e, &offset, 1.1f);
        offset.z = -100.0f;
        fn_800A1780(e, &offset, 1.1f);
        e->state92++;
        e->valueA4 = 0.0f;
    }
        /* fall through */
    case 2:
        e->valueA4 += step;
        if (e->valueA4 >= 60.0f) {
            e->state92++;
        }
        break;
    case 3: {
        GameWorldObject *object = e->objectFE4;

        if (object != NULL && fn_800C3358(object, 0x11F)) {
            VALUEC9(object) = 1;
            object->valueA4 = 1;
            object->flagsD0 &= ~0x2000;
            object->valueC4 = 0.85f;
            object->valueD4 = 0;
            object->value9C = 0.03f;
        }
        e->valueA4 = 0.0f;
        e->state92++;
    }
        /* fall through */
    case 4:
        if ((e->valueA4 += step) >= 30.0) {
            e->state92++;
        }
        break;
    case 5:
        if (e->state93 & 1) {
            fn_800F47C8(-1, 0x40007, 0x96, 1, 0xFF, 0.0f, e->transform.position.x, e->transform.position.y + 50.0f,
                        e->transform.position.z + 530.0f, 0x202, 0);
            fn_800F47C8(-1, 0x40007, 0x96, 1, 0xFF, 3.1415927f, e->transform.position.x,
                        e->transform.position.y + 50.0f, e->transform.position.z - 530.0f, 0x202, 0);
        } else {
            fn_800F47C8(-1, 0x40007, 0x96, 1, 0xFF, 0.0f, e->transform.position.x, e->transform.position.y - 20.0f,
                        e->transform.position.z + 530.0f, 0x202, 0);
            fn_800F47C8(-1, 0x40007, 0x96, 1, 0xFF, 3.1415927f, e->transform.position.x,
                        e->transform.position.y - 20.0f, e->transform.position.z - 530.0f, 0x202, 0);
        }
        fn_80129E1C(e, 3, 0);
        e->state92++;
        e->valueA4 = 0.0f;
        /* fall through */
    case 6:
        e->valueA4 += step;
        if (e->valueA4 >= 60.0f) {
            e->state92++;
        }
        break;
    case 7:
        e->state92++;
        e->flags8C = (e->flags8C & ~0x700) | 0x10;
        /* fall through */
    case 8:
        e->alpha277 -= 8;
        if (e->alpha277 < 8) {
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
    if (e->state95 == 2) {
        e->value7EC = step * 1.8f;
    }
}

/* Lowers value7EC and moves position.y by it, stopping 50 above referenceY, sets value7EC again from the time
   step, then runs the state machine on state92: 0 clears valueA4 and changes flags8C, 1 counts alpha277 up to
   255, and 2 moves the entity towards lbl_802C6280, in z while they are more than 300 apart and in y while they
   are 100 to 200 apart, and calls fn_800FE8D8 once valueA4 reaches 240. */
void fn_8008A2D0(GameEntity *e) {
    f32 step = GAME->value52484;
    GameEntity *player = &lbl_802C6280;

    if (!(GAME->flagsA80 & 0x2000)) {
        e->value7EC -= step * 1.8f;
        if (e->value7EC < -11.0f) {
            e->value7EC = -11.0f;
        }
        e->transform.position.y += e->value7EC * step;
    }
    if (e->transform.position.y < e->referenceY + 50.0f) {
        e->value260 = e->referenceY + 50.0f;
        e->transform.position.y = e->referenceY + 50.0f;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->state7E7 = 0;
    }
    e->value7EC = step * 0.9f;
    switch (e->state92) {
    case 0:
        e->state92++;
        e->valueA4 = 0.0f;
        e->flags8C = (e->flags8C & ~0x700) | 0x10;
        /* fall through */
    case 1:
        e->value7EC = step * 1.8f;
        e->alpha277 += 12;
        if (e->alpha277 >= 240) {
            e->alpha277 = 255;
            e->flags8C |= 0x700;
            e->flags8C &= ~0x10;
            e->state92++;
        }
        break;
    case 2:
        if (e->transform.position.z < player->transform.position.z + 300.0f &&
            e->transform.position.z < player->transform.position.z + 400.0f) {
            e->transform.position.z += 4.0f;
        }
        if (e->transform.position.z > player->transform.position.z - 300.0f &&
            e->transform.position.z > player->transform.position.z - 400.0f) {
            e->transform.position.z -= 4.0f;
        }
        if (e->transform.position.y > player->transform.position.y + 100.0f &&
            e->transform.position.y < player->transform.position.y + 200.0f) {
            e->transform.position.y -= 8.0f;
        }
        if (e->transform.position.y < player->transform.position.y - 100.0f &&
            e->transform.position.y > player->transform.position.y - 200.0f) {
            e->transform.position.y += 8.0f;
        }
        e->valueA4 += step;
        if (e->valueA4 >= 240.0f) {
            fn_800FE8D8(e, 1, 1, 3, 1);
        }
        break;
    }
}
