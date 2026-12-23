#include "game.h"

void fn_80015054(GameEntity *, s32);
void fn_8004AF6C(GameEntity *, int);
void fn_8004B1A4(GameEntity *);
void fn_800A23F8(GameEntity *, void (*)(GameEntity *, int), int, int, f32);
void fn_800A26D0(GameEntity *);
int fn_800A28E8(int);
GameWorldObject *fn_800C503C(int, int, u32, int);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
extern u16 lbl_80216C88[];

/* Placeholder: this constant belongs to fn_8004912C. */
const f32 lbl_801F9D98 __attribute__((section(".rodata"))) = 1.0f;

/* Chance threshold (out of 999) by hundreds of the entity's counter at 0xFB4 */
static inline u16 limitFor(u32 level) {
    if (level > 6) {
        return 10000;
    }
    return lbl_80216C88[level];
}

/* 1 when b's height is within range of a's */
static inline int inRangeY(GameEntity *a, GameEntity *b, f32 range) {
    int result = 1;

    if (a->transform.position.y - range > b->transform.position.y) {
        result = 0;
    }
    if (a->transform.position.y + range < b->transform.position.y) {
        result = 0;
    }
    return result;
}

/* State handler driven by state92: state 0 plays a sound and an animation and may switch to state 2, states 1 and 2
 * wait for the animation and leave through fn_800FE8C0; states 3 and 4 do the same after creating object 0x107. */
void fn_800491D0(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    u32 roll;

    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_8004B1A4(e);
        }
        fn_80015054(e, 0);
        roll = fn_8019D630() & 3;
        switch (roll) {
        case 0:
            fn_80129E1C(e, 3, 0);
            break;
        case 1:
            fn_80129E1C(e, 4, 0);
            break;
        case 2:
            fn_80129E1C(e, 5, 0);
            break;
        case 3:
            fn_80129E1C(e, 3, 0);
            break;
        }
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (e->state1041 == 2) {
            fn_800A26D0(e);
        }
        if (e->timer7DC <= 0.0f) {
            e->countFB4 += fn_800A28E8(150);
        }
        if (e->transform.rotation.y <= 1.5707964f) {
            e->transform.rotation.y = 0.0f;
            if (e->target820.z > e->transform.position.z) {
                fn_800E348C(e, 0x10, 0, 0x10, 3);
            } else {
                fn_800E348C(e, 0x14, 0, 0x10, 3);
            }
        } else {
            e->transform.rotation.y = 3.1415927f;
            if (e->target820.z > e->transform.position.z) {
                fn_800E348C(e, 0x14, 0, 0x10, 3);
            } else {
                fn_800E348C(e, 0x10, 0, 0x10, 3);
            }
        }
        if (e->value7C4 <= 0.0f) {
            e->value7C4 = 60.0f;
        }
        if (e->state91 != 3) {
            e->state830 = 0;
        } else {
            e->flags7A8 |= 0x10;
        }
        e->flags8C |= 0x8000;
        e->state92++;
        roll = fn_8019D6A4() * 999.0f;
        if (roll <= limitFor((s16)(e->countFB4 / 100))) {
            if (inRangeY(player, e, 100.5f)) {
                e->state92 = 2;
            }
        }
        if (e->timer7DC <= 0.0f) {
            fn_800A23F8(e, fn_8004AF6C, 12000, 30000, 4.0f);
        }
    case 1:
    case 2:
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) == 0) {
            break;
        }
        if ((s16)e->value1050 > 0) {
            e->state830 = 0;
        }
        if (e->state91 == 3) {
            e->flags7A8 &= ~0x10;
        }
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->timer7DC <= 0.0f) {
            if (fn_800E95A8(&e->transform, &player->transform) != 0 && e->state92 == 2) {
                fn_800FE8C0(e, 1, 3);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        } else {
            fn_800FE8C0(e, 1, 7);
        }
        break;
    case 3:
        fn_800E348C(e, 0x10, 0, 0x10, 0);
        if ((fn_8019D630() & 3) > 1) {
            fn_80129E1C(e, 3, 0);
        }
        object = fn_800C503C(0x107, 1, e->value84, 3);
        if (object != NULL) {
            object->flagsD0 |= 0x2008;
            if (e->transform.rotation.y >= 1.5707964f) {
                object->flagsD0 |= 4;
            }
            object->value238 = 10.0f;
            object->position90.z = 1.2f;
        }
        e->state92++;
    case 4:
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) == 0) {
            break;
        }
        e->state830 = 0;
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->timer7DC <= 0.0f) {
            fn_800FE8C0(e, 1, 1);
        } else {
            fn_800FE8C0(e, 1, 7);
        }
        break;
    }
}
