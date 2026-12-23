#include "game.h"
#include "game_entity.h"

/* Fields GameEntity does not name yet (0x9E, 0xA0, 0xA2, 0xDC). */
typedef struct EntityExtra {
    u8 pad0[0x9E];
    s16 value9E;
    s16 valueA0;
    s16 valueA2;
    u8 padA4[0xDC - 0xA4];
    f32 valueDC;
} EntityExtra;
#define EX(e) ((EntityExtra *)(e))

int fn_8004D6F4(GameEntity *, int, int);
void fn_8004DFE0(GameEntity *, int);
void fn_8004E598(GameEntity *, int, int);
void fn_800A1780(GameEntity *, f32 *, f32);
void fn_800A1B68(GameEntity *);
void fn_800DD9A0(GameEntity *, void *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
int fn_800FAC90(GameEntity *, int, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_80129E1C(GameEntity *, int, int);
int fn_8019D630(void);
extern u8 lbl_8021742C[];
extern u8 lbl_80217544[];
extern u8 lbl_8021757C[];
extern GameVec3 lbl_802C62E0;

void fn_8004F998(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    f32 range = 62500.0f;
    f32 vec[3];
    f32 d;

    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        fn_800DD9A0(e, lbl_8021742C);
        e->count9BC = 0;
        e->value2E8 = 800.0f;
        e->flags7A8 &= ~0x10;
        fn_800A1B68(e);
        e->value796 = 0;
        e->timer7DC = 0.0f;
        e->flags7A8 &= ~0x100;
        e->value1050 = 0x32;
        e->state1041 = 1;
        fn_8004DFE0(e, 0);
        fn_800E348C(e, 0xC, 0, 1, 2);
        if (lbl_802C62E0.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = 3.1415927f;
        }
        EX(e)->valueA2 = 0;
        e->index9C = 0;
        e->valueA4 = 0.0f;
        e->state92 = 1;
    case 1:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(e, dt * 12.0f, e->transform.rotation.y);
        d = e->transform.position.z - lbl_802C62E0.z;
        if (d < 0.0f) {
            d = -d;
        }
        if (e->value1042 != 0 ? d < 350.0f : d < 150.0f) {
            if (e->valueA4 > 30.0f) {
                e->index9C = 0;
                e->state92 = 3;
            } else {
                e->state92++;
            }
        }
        break;
    case 2:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        d = e->transform.position.z - lbl_802C62E0.z;
        if (d < 0.0f) {
            d = -d;
        }
        if (e->valueA4 > 30.0f) {
            if (d > 350.0f) {
                fn_8004DFE0(e, 1);
                fn_8004D6F4(e, 1, 7);
            } else if (e->value1042 != 0) {
                e->valueA4 = 0.0f;
            } else {
                e->state92++;
            }
        }
        break;
    case 3:
        fn_800E348C(e, 0xC, 0, 1, 2);
        if (e->value1042 != 0) {
            e->valueA4 = 0.0f;
            e->state92--;
        } else {
            if (lbl_802C62E0.z > e->transform.position.z) {
                e->angle2EC = 0.0f;
            } else {
                e->angle2EC = 3.1415927f;
            }
            EX(e)->valueA0 = 0;
            e->valueA4 = 0.0f;
            EX(e)->value9E = fn_8019D630() & 1;
            vec[0] = 0.0f;
            vec[1] = EX(e)->value9E != 0 ? 120.0f : 30.0f;
            if (e->index9C <= 4) {
                if (e->transform.position.z < lbl_802C62E0.z) {
                    vec[2] = e->transform.rotation.y > 1.5707964f ? 110.0f : 160.0f;
                } else {
                    vec[2] = e->transform.rotation.y > 1.5707964f ? -160.0f : -110.0f;
                }
                fn_800A1780(e, vec, 1.1f);
            }
            e->value9E0 = 0.0f;
            if (e->index9C <= 4) {
                if (EX(e)->value9E != 0) {
                    fn_80129E1C(e, 7, 0);
                } else {
                    fn_80129E1C(e, 8, 0);
                }
            }
            fn_800E36CC(e);
            e->state92++;
        }
        break;
    case 4:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 12.0f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->flags174 & 0x10000) {
            if (++EX(e)->valueA0 > 2) {
                e->value796 = 0;
                EX(e)->valueA0 = 0;
                if (e->index9C > 4) {
                    fn_8004DFE0(e, 1);
                    if (e->count9BC == 5) {
                        e->state830 = 0;
                        e->value1050 = 0;
                        e->state1041 = 0;
                        fn_8004D6F4(e, 1, 0xA);
                    } else {
                        fn_8004D6F4(e, 1, 7);
                    }
                } else {
                    if (EX(e)->value9E & 1) {
                        fn_800E348C(e, 0xA, 0, 1, 6);
                        e->state92 = 5;
                    } else {
                        fn_800E348C(e, 0xB, 0, 1, 6);
                        e->state92 = 7;
                    }
                    e->value796 = 0;
                }
            }
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        fn_800E36CC(e);
        if (!(EX(e)->valueDC > 0.0f)) {
            if (e->value796 != 0 && e->state93 == 0) {
                e->state93 = 1;
            }
            if (e->state93 == 0) {
                if (e->state92 == 5) {
                    fn_800DD9A0(e, lbl_80217544);
                } else if (e->state92 == 7) {
                    fn_800DD9A0(e, lbl_8021757C);
                }
                if (e->state92 == 5) {
                    if (fn_800FAC90(e, 1, range) > 0) {
                        e->state92 = 6;
                        e->count9BC++;
                    }
                    if (e->count9BC == 5) {
                        EX(e)->valueA0 = 100;
                        break;
                    }
                } else if (e->state92 == 7) {
                    if (fn_800FAC90(e, 0, range) > 0) {
                        e->state92 = 8;
                        e->count9BC++;
                    }
                    if (e->count9BC == 5) {
                        EX(e)->valueA0 = 100;
                        break;
                    }
                }
            }
            e->value796 = 0;
        }
        if (e->flags174 & 0x10000) {
            e->state93 = 0;
            e->value796 = 0;
            if (++EX(e)->valueA0 > 1) {
                d = e->transform.position.z - lbl_802C62E0.z;
                if (d < 0.0f) {
                    d = -d;
                }
                if (d > 350.0f) {
                    fn_8004DFE0(e, 1);
                    fn_8004D6F4(e, 1, 0);
                } else {
                    e->state92 = 3;
                    e->index9C++;
                }
            } else if (e->index9C & 1) {
                if (e->state95 == 1) {
                    fn_8004E598(e, 2, 0);
                } else if (e->state95 == 0 && e->transform.position.y + 200.0f < lbl_802C62E0.y) {
                    fn_8004E598(e, 2, 0);
                }
            }
        }
        break;
    }
    if ((e->flags9B6 & 0x40) && e->objectFEC != 0) {
        if (EX(e)->valueA2++ > 15) {
            if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
                fn_80129E1C(e, 0xC, 0);
                EX(e)->valueA2 = 0;
            }
        }
    }
}
