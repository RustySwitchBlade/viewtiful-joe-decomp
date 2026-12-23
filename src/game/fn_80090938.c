#include "game.h"

/* The source of a hit, as the entity's hit block points to it. */
typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

/* Entity fields game_entity.h does not name. */
typedef struct LimitEntity {
    u8 pad0[0x58C];
    f32 value58C;
    u8 pad590[0x5A4 - 0x590];
    f32 value5A4;
} LimitEntity;

/* The table fn_800DD9A0 takes. */
typedef struct EntityTable {
    u32 words0[7];
    f32 value1C;
    u32 words20[6];
} EntityTable;

f32 cosf(f32);
void fn_800A28EC(GameEntity *e, int a);
void fn_800A402C(GameEntity *e);
int fn_800C3358(void *object, int id);
void fn_800DD4C4(GameEntity *e);
void fn_800A0C40(GameEntity *e, const GameVec3 *offset, int a, f32 b);
void fn_8019CAC0(void *object);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
void fn_800FE8C0(GameEntity *e, int a, int b);
void fn_801A8D30(GameEntity *e, f32 value);
void fn_8009348C(GameEntity *e);
extern void (*lbl_8021C100[])(GameEntity *);
extern void (*lbl_8021C11C[])(GameEntity *);
extern EntityTable lbl_8021C148;
extern u8 lbl_8021C180[];
extern u8 lbl_8021C1B8[];
extern u8 lbl_8021C1F0[];
extern u8 lbl_8021C228[];

/* Copies value52478 into value100. While mode15B is 0, keeps the entity at or below a height, runs the handler kind90
   selects unless 0x2000 is set in flagsA80, and holds position.x at 0 if flags7A8 has bit 1; while it is 2, calls
   fn_800A28EC. With 0x80000000 in flags7A8 it then clears objectFE0 and calls fn_800A402C; otherwise it calls
   fn_800DD9A0 with a copy of the table scaled by value78, unless 0x10 is set there, and fn_800DD4C4. */
void fn_80090938(GameEntity *e) {
    f32 limit;

    e->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        limit = e->limit2E0 - (((LimitEntity *)e)->value58C + ((LimitEntity *)e)->value5A4);
        if (e->transform.position.y > limit) {
            e->transform.position.y = limit;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_8021C100[e->kind90](e);
        } else {
            e->state830 = 0;
        }
        if (e->flags7A8 & 1) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if (e->flags7A8 & 0x80000000) {
        if (e->objectFE0 != NULL) {
            if (fn_800C3358(e->objectFE0, 0x104)) {
                fn_8019CAC0(e->objectFE0);
            }
            e->objectFE0 = NULL;
        }
        fn_800A402C(e);
        return;
    }
    if (!(e->flags7A8 & 0x10)) {
        EntityTable table = lbl_8021C148;

        table.value1C *= e->value78;
        fn_800DD9A0(e, &table);
    }
    fn_800DD4C4(e);
}

/* Without a hit: lowers timerB0 while flag7D0 is set and calls fn_800FE8C0 once it is below 0. While it is 60 or less,
   toggles 0x100 in flags7A8, lowers value275 and value276 to 60 and offsets the three scale values by the cosine of
   timerAC. With a hit: calls fn_800FE8C0 by the source's flags, but only while flagsAA4 has bit 0x40000000 and
   value52453 is not 0, and keeps the flags' bit 0x200 in toggle7D2. */
void fn_80090AE8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    HitSource *source;
    GameWorldObject *object;

    if (e->kind90 == 3) {
        return;
    }
    if (hit->count102 == 0) {
        if (lbl_803381B0->flagsA80 & 0x800000) {
            return;
        }
        if (e->flag7D0 != 0) {
            e->timerB0 -= dt;
        }
        if (e->timerB0 < 0.0f) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_800FE8C0(e, 3, 1);
            } else {
                fn_800FE8C0(e, 3, 0);
            }
        } else if (e->timerB0 <= 60.0f) {
            if (!(e->flags7A8 & 0x100)) {
                GameVec3 offset;
                offset.x = 0.0f;
                offset.y = 65.0f;
                offset.z = 0.0f;
                e->flags7A8 |= 0x100;
                e->timer7DC = 1000.0f;
                fn_800A0C40(e, &offset, 0, 1.8f);
            } else {
                e->flags7A8 &= ~0x100;
                e->timer7DC = 0.0f;
            }
            if (e->value275 > 60) {
                e->value275 -= 6;
                if (e->value275 < 60) {
                    e->value275 = 60;
                }
            }
            if (e->value276 > 60) {
                e->value276 -= 6;
                if (e->value276 < 60) {
                    e->value276 = 60;
                }
            }
            e->timerAC += dt * 0.6f;
            while (e->timerAC >= GAME_PI) {
                e->timerAC -= GAME_TAU;
            }
            while (e->timerAC <= -GAME_PI) {
                e->timerAC += GAME_TAU;
            }
            e->value78 = e->value7C4 + cosf(e->timerAC) * 0.15f * dt;
            e->value7C = e->value7C8 + cosf(e->timerAC) * 0.2f * dt;
            e->scale80 = e->value7CC + cosf(e->timerAC) * 0.15f * dt;
            if (e->objectFE0 != NULL) {
                object = e->objectFE0;
                object->position.y = 20.0f;
                object->position.z = -10.0f;
            }
            if (e->timerB0 <= 30.0f) {
                if (e->objectFE0 != NULL) {
                    fn_8019CAC0(e->objectFE0);
                    e->objectFE0 = NULL;
                }
            }
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_800FE8C0(e, 3, 1);
            }
        } else if (e->timerB0 <= 120.0f) {
            if (e->objectFE0 != NULL) {
                object = e->objectFE0;
                object->position.y = 30.0f;
                object->position.z = -20.0f;
            }
        }
    } else {
        e->valueFAC = 1000;
        source = hit->sourceC0;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            if (source->flags38 & 0x100000) {
                fn_800FE8C0(e, 2, 3);
            } else if (source->flags38 & 0x40) {
                fn_800FE8C0(e, 2, 6);
            } else if (source->flags38 & 0x10) {
                fn_800FE8C0(e, 2, 5);
            } else {
                fn_800FE8C0(e, 2, 4);
            }
        }
        if (source->flags38 & 0x200) {
            e->toggle7D2 = 1;
        } else {
            e->toggle7D2 = 0;
        }
    }
}

/* Sets up the entity: flags, three scale values with their limits, and the tables its state95 selects. */
void fn_80090E94(GameEntity *e) {
    e->flags8C &= ~0x700;
    if (e->state95 == 1 || e->state95 == 3) {
        e->flags8C &= ~0x8000;
    }
    e->flags8C |= 0x10;
    e->value2E8 = 100.0f;
    e->valueFAC = 1000;
    e->value1267 = 0;
    fn_800E348C(e, 0, 0, 0x80000401, 0);
    if (e->state95 == 3) {
        e->flags17C &= 0x7FFFFFFF;
    } else {
        e->flags17C &= ~0x08000000;
    }
    e->flags17C &= 0x8FFFFFFF;
    e->timerB0 = 240.0f;
    if (e->state95 == 2) {
        e->value7C4 = 1.5f;
        e->value78 = 1.5f;
        e->value7C8 = 1.5f;
        e->value7C = 1.5f;
        e->value7CC = 1.5f;
        e->scale80 = 1.5f;
        fn_800DD9A0(e, lbl_8021C1F0);
        fn_800DD9A0(e, lbl_8021C228);
        fn_800FE8C0(e, 1, 0);
    } else {
        fn_8009348C(e);
        e->value7C4 = 1.0f;
        e->value78 = 1.0f;
        e->value7C8 = 1.0f;
        e->value7C = 1.0f;
        e->value7CC = 1.0f;
        e->scale80 = 1.0f;
        fn_800DD9A0(e, lbl_8021C180);
        if (e->state95 == 3) {
            e->flags8C &= ~0x9000;
            e->flags8C |= 0x100000;
            e->flags7A8 |= 0x10;
            fn_800FE8C0(e, 1, 3);
        } else {
            fn_800DD9A0(e, lbl_8021C1B8);
            fn_800FE8C0(e, 1, 2);
        }
    }
}

void fn_80091060(GameEntity *e) {
    lbl_8021C11C[e->state91](e);
}

/* Lowers the y speed and moves y, stops it at the lower limit, clears bit 0x10 of flags7A8 and runs fn_800E36CC. */
void fn_80091098(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    f32 floorY;
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        e->value7EC -= 2.0f * dt;
        if (e->value7EC < -22.0f) {
            e->value7EC = -22.0f;
        }
        e->transform.position.y += e->value7EC * dt;
    }
    floorY = e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4));
    if (e->transform.position.y < floorY) {
        e->value260 = floorY;
        e->transform.position.y = floorY;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->state7E7 = 0;
    }
    e->flags7A8 &= ~0x10;
    fn_800E36CC(e);
}

/* Lowers the y speed and moves y, stops it at the lower limit, then steps the state92 machine: set a y angle of 0 or
   pi and move along it while three values rise to their limits, then start again with smaller speeds each time y is
   at the lower limit; state93 counts the repeats. */
void fn_8009115C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    f32 floorY;
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        e->value7EC -= 2.0f * dt;
        if (e->value7EC < -22.0f) {
            e->value7EC = -22.0f;
        }
        e->transform.position.y += e->value7EC * dt;
    }
    floorY = e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4));
    if (e->transform.position.y < floorY) {
        e->value260 = floorY;
        e->transform.position.y = floorY;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->state7E7 = 0;
    }
    switch (e->state92) {
    case 0:
        e->state7E7 = 1;
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->value7EC = 12.0f;
        e->speed7F0 = 5.6f;
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->flags7A8 |= 1;
        e->flags8C |= 0x9000;
        fn_801A8D30(e, 1.0f);
        e->state92++;
    case 1: {
        f32 step = dt * 0.03f;
        e->value78 += step;
        if (e->value78 > e->value7C4) {
            e->value78 = e->value7C4;
        }
        e->value7C += step;
        if (e->value7C > e->value7C8) {
            e->value7C = e->value7C8;
        }
        e->scale80 += step;
        if (e->scale80 > e->value7CC) {
            e->scale80 = e->value7CC;
        }
        if (e->value7EC > 0.0f) {
            e->value7EC = dt * 1.4f + e->value7EC;
        } else {
            e->value7EC = dt * 0.7f + e->value7EC;
        }
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        fn_800E9668(&e->transform, &e->offset268);
        if (e->transform.position.x < 0.0f) {
            e->transform.position.x = 0.0f;
            e->flags7A8 &= ~0x10;
        }
        if (e->transform.position.y <= e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4))) {
            if (e->state7E7 == 0) {
                e->state93 = 0;
                e->state92++;
                e->flags7A8 |= 1;
                e->flags7A8 &= ~0x10;
            }
        }
        break;
    }
    case 2:
        e->state7E7 = 1;
        e->value7EC = 12.0f - (f32)(e->state93 * 2);
        if (e->value7EC < 0.0f) {
            e->value7EC = 1.0f;
        }
        e->speed7F0 = 5.6f - (f32)(e->state93 * 2);
        if (e->speed7F0 < 0.0f) {
            e->speed7F0 = 1.0f;
        }
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->state92++;
    case 3:
        if (e->value7D1 == 0) {
            fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        }
        if (e->transform.position.y <= e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4))) {
            if (e->state7E7 == 0) {
                e->state93++;
                if (e->state93 <= 4) {
                    e->state92 = 2;
                } else {
                    fn_800FE8C0(e, 1, 0);
                }
            }
        }
        break;
    }
}
