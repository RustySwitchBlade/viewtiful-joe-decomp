#include "game.h"
#include "game_entity.h"

/* What fn_8019D610 returns after following the 0x84 links; only the position is used here. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The object at 0x1060: a 3x4 matrix, then a position and a rotation. */
typedef struct LinkedObject {
    GameMatrix matrix;
    u8 pad30[0x60 - 0x30];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x250 - 0x78];
    u8 link250[0x25C - 0x250];
    GameVec3 position25C;
} LinkedObject;

void fn_80012538(GameEntity *);
void fn_80015054(GameEntity *, s32);
void fn_80018CE0(GameEntity *);
void fn_80018CF0(GameEntity *, int, int);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800A0740(GameEntity *, int);
void fn_800A0A24(GameEntity *, s32);
void fn_800A1198(GameEntity *);
void fn_800A1B68(GameEntity *);
GameWorldObject *fn_800A2080(GameEntity *, GameVec3 *);
void fn_800A26D0(GameEntity *);
void fn_800A270C(GameEntity *, s32);
int fn_800A28E8(int);
void fn_800A28EC(GameEntity *, s32);
void fn_800A402C(GameEntity *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800DD4C4(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800EA618(void *, GameEntity *, int);
void fn_800F947C(s32, GameVec3 *, s32);
void fn_800FA450(GameEntity *, s32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_80129D10(s32, s32);
int fn_80129E1C(GameEntity *, int, int);
void fn_8019BF80(s32);
ModelNode *fn_8019D610(u32, s32);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
extern u8 lbl_80214120[];
extern u8 lbl_80214190[];
extern u8 lbl_802141C8[];
extern u8 lbl_80214270[];
extern u8 lbl_802142A8[];
extern u8 lbl_802142E0[];
extern void (*lbl_8021E6D0[])(GameEntity *);
extern void (*lbl_8021E6EC[])(GameEntity *);
extern void (*lbl_8021E6FC[])(GameEntity *);

/* Limits y to limit2E0 and calls the kind90 handler while mode15B is 0, then calls fn_800A402C if the top bit of
 * flags7A8 is set, or else the update functions below (the tables only while flags7A8 bit 0x10 is clear). */
void fn_800B5EC8(GameEntity *e) {
    e->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (e->transform.position.y > e->limit2E0) {
            e->value260 = e->limit2E0;
            e->transform.position.y = e->limit2E0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_8021E6D0[e->kind90](e);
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
        fn_800A402C(e);
        return;
    }
    if (!(e->flags7A8 & 0x10)) {
        fn_800DD9A0(e, lbl_80214190);
        fn_800DD9A0(e, lbl_802141C8);
        fn_800DD9A0(e, lbl_80214270);
        fn_800DD9A0(e, lbl_802142A8);
    }
    fn_800DD4C4(e);
    fn_800A0A24(e, 2);
}

void fn_800B6010(GameEntity *e) {
    if (e->value6EA != 0) {
        fn_800A270C(e, 100);
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        }
    }
}

/* Sets the entity up from state95 (bits 6 and 7 choose flag7D0, the low 3 bits stay) and keeps what fn_8009F3C4 returns
 * at 0x1060. */
void fn_800B6068(GameEntity *e) {
    GameEntity *owner;

    if (e->state95 & 0x80) {
        e->flag7D0 = 2;
    } else if (e->state95 & 0x40) {
        e->flag7D0 = 1;
    } else {
        e->flag7D0 = 0;
    }
    e->state95 &= 7;
    e->flags8C |= 0x10000;
    e->value2E8 = 1000.0f;
    if (e->state95 == 0) {
        e->state95 = 2;
    }
    fn_800DD9A0(e, lbl_80214120);
    fn_800DD9A0(e, lbl_802142E0);
    e->value832 = 50;
    *(f32 *)((u8 *)e + 0x1048) = 110.0f;
    *(f32 *)((u8 *)e + 0x104C) = 40.0f;
    fn_800E348C(e, 0x8D, 0, 0x80000401, 0);
    fn_80018CE0(e);
    e->valueFAC = 1000;
    e->flags17C &= ~0x3C00000;
    e->valueFAC += (fn_8019D630() & 3) * 100;
    e->flags17C &= ~0xF000;
    if (e->state95 == 1) {
        e->flags17C |= 0x8000;
    }
    if (e->state95 == 2) {
        e->flags17C |= 0x2000;
    }
    fn_80018CF0(e, 1, 1);
    e->count7D4 = 1;
    e->flags7A8 |= 1;
    fn_800A0740(e, e->valueFAC);
    owner = fn_8009F3C4(-1, 0x2B007, 0xBC, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, e->value831, e->group794);
    if (owner != NULL) {
        fn_800EA618(&owner->unk250, e, 0x10);
    }
    e->owner1060 = owner;
    e->value7C8 = e->transform.position.y;
    fn_800FE8C0(e, 1, 3);
}

/* Runs the state91 handler, then calls fn_800FE8C0 when the entity at 0x1060 is missing, has bit 0 of flags8C clear or
 * has kind90 3. */
void fn_800B6250(GameEntity *e) {
    GameEntity *owner = e->owner1060;

    lbl_8021E6EC[e->state91](e);
    if (owner != NULL) {
        if (!(owner->flags8C & 1) || owner->kind90 == 3) {
            e->owner1060 = NULL;
            fn_800FE8C0(e, 3, 1);
        }
    } else {
        e->owner1060 = NULL;
        fn_800FE8C0(e, 3, 1);
    }
}

/* State handler driven by state92: starts animation 0x8D, counts value7C4 up to 96 and leaves through fn_800FE8C0. */
void fn_800B62E8(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x8D, 0, 1, 4);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->value7C4 += step;
        if (e->value7C4 >= 96.0f) {
            e->value7C4 = 0.0f;
            fn_800FE8C0(e, 1, 2);
        }
        break;
    }
}

/* The same code as fn_800B62E8. */
void fn_800B63A4(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x8D, 0, 1, 4);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->value7C4 += step;
        if (e->value7C4 >= 96.0f) {
            e->value7C4 = 0.0f;
            fn_800FE8C0(e, 1, 2);
        }
        break;
    }
}

/* State handler driven by state92: moves along rotation.y at a speed (target7B8.z) that falls from 30 to 3, and leaves
 * through fn_800FE8C0 once z is 500 away from where it started. */
void fn_800B6460(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    f32 distance;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x8D, 0, 1, 4);
        e->target7B8.z = 30.0f;
        e->value7B4 = e->transform.position.z;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, e->target7B8.z * step, e->transform.rotation.y);
        distance = e->transform.position.z - e->value7B4;
        if ((distance < 0.0f ? -distance : distance) >= 500.0f) {
            fn_800FE8C0(e, 1, 2);
        }
        e->target7B8.z -= step;
        if (e->target7B8.z <= 3.0f) {
            e->target7B8.z = 3.0f;
        }
        break;
    }
}

/* State handler driven by state92: state 0 picks an animation from rotation.y, the side target820 is on and value105A,
 * state 1 leaves through fn_800FE8C0 when it ends. It also leaves as fn_800B6250 does. timer7DC counts down; once it
 * is below 0 it is reset to 0 and fn_800A1B68 is called. */
void fn_800B6588(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *owner = e->owner1060;
    int animation;

    switch (e->state92) {
    case 0:
        e->count7D4 = 1;
        if (e->flags7A8 & 0x200) {
            fn_80012538(e);
        }
        fn_80015054(e, 0);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (!(lbl_803381B0->flagsAA4 & 0x08000000) && e->state1041 == 2) {
            fn_800A26D0(e);
        }
        if (e->timer7DC <= 0.0f) {
            e->countFB4 += fn_800A28E8(150);
        } else {
            fn_800FA450(player, 1);
        }
        if (owner == NULL) {
            fn_800E348C(e, 0x22, 0, 0x11, 0);
        } else {
            if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
                animation = e->value105A == 0 ? 0x1D : 0x1E;
            } else if (e->value105A == 0) {
                if (e->transform.rotation.y <= 1.5707964f) {
                    e->transform.rotation.y = 0.0f;
                    animation = e->target820.z > e->transform.position.z ? 0x19 : 0x1A;
                } else {
                    e->transform.rotation.y = 3.1415927f;
                    animation = e->target820.z > e->transform.position.z ? 0x1A : 0x19;
                }
            } else {
                if (e->transform.rotation.y <= 1.5707964f) {
                    e->transform.rotation.y = 0.0f;
                    animation = e->target820.z > e->transform.position.z ? 0x1B : 0x1C;
                } else {
                    e->transform.rotation.y = 3.1415927f;
                    animation = e->target820.z > e->transform.position.z ? 0x1C : 0x1B;
                }
            }
            fn_800E348C(e, animation, 0, 0x10, 0);
        }
        if ((fn_8019D630() & 3) > 1) {
            fn_80129E1C(e, 3, 0);
        }
        e->state830 = 0;
        e->flags8C |= 0x8000;
        e->value7D8++;
        e->flags17C &= ~0xF000;
        if (e->state95 == 1) {
            e->flags17C |= 0x8000;
        }
        if (e->state95 == 2) {
            e->flags17C |= 0x2000;
        }
        e->state92++;
    case 1:
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) != 0) {
            if ((s16)e->value1050 > 0) {
                e->state830 = 0;
            }
            fn_800FE8C0(e, 1, 0);
        }
        if (owner != NULL) {
            if (!(owner->flags8C & 1) || owner->kind90 == 3) {
                e->owner1060 = NULL;
                fn_800FE8C0(e, 3, 1);
            }
        } else {
            e->owner1060 = NULL;
            fn_800FE8C0(e, 3, 1);
        }
        break;
    }

    if (e->timer7DC < 0.0f) {
        fn_800A1B68(e);
        e->timer7DC = 0.0f;
        e->flags7A8 &= ~0x100;
    } else {
        e->timer7DC -= 1.0f;
    }
}

/* Calls the state91 handler. */
void fn_800B6904(GameEntity *e) {
    lbl_8021E6FC[e->state91](e);
}

/*
 * Creates six world objects (0xE2-0xE5) at nodes linked from the entity, sets vector58 of each from random numbers and
 * updates the entity's flags. Then places the object at 0x1060, if there is one, at its matrix's translation and adds the
 * entity's y rotation, less a quarter turn, to its own. The first part is nearly the same code as fn_80044F0C.
 * baseY is a matching aid: a named local, so that its constant is loaded before the loop.
 */
void fn_800B693C(GameEntity *e) {
    GameVec3 v;
    u32 i;
    GameWorldObject *object;
    LinkedObject *linked;
    GameEntity *player = &lbl_802C6280;

    if (e->value82C < 0) {
        fn_800FA450(player, 2);
    }
    if ((fn_8019D630() & 3) > 1) {
        i = fn_8019D630() & 3;
        if (i == 0) {
            fn_80129E1C(e, 0x24, 0);
        } else if (i <= 2) {
            fn_80129E1C(e, 0x25, 0);
        } else {
            fn_80129E1C(e, 0x26, 0);
        }
    }
    if (lbl_803381B0->modeC8C == 2 && lbl_803381B0->padC8D[0] == 0) {
        if (e->transform.position.y >= 400.0f) {
            fn_800F947C(0, &e->transform.position, e->value831);
            fn_800A1198(e);
        }
    } else {
        fn_800F947C(0, &e->transform.position, e->value831);
        fn_800A1198(e);
    }
    for (i = 0; i <= 5; i++) {
        object = NULL;
        switch (i) {
        case 0:
            v.x = fn_8019D6A4() * 10.0f + 5.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + 10.0f;
            v.z = fn_8019D704() * 10.0f;
            object = fn_800C513C(0xE3, 2, &fn_8019D610(e->value84, 2)->positionA0);
            break;
        case 1:
            v.x = fn_8019D6A4() * 20.0f + 5.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + 17.0f;
            v.z = fn_8019D704() * 7.0f;
            object = fn_800C513C(0xE2, 2, &fn_8019D610(e->value84, 4)->positionA0);
            break;
        case 2:
            v.x = fn_8019D6A4() * 8.0f;
            v.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
            v.z = -4.0f - (f32)(i * (fn_8019D630() & 3));
            object = fn_800C513C(0xE4, 2, &fn_8019D610(e->value84, 7)->positionA0);
            break;
        case 3:
            v.x = fn_8019D6A4() * 12.0f;
            v.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
            v.z = (f32)(i * (fn_8019D630() & 3)) + 4.0f;
            object = fn_800C513C(0xE4, 2, &fn_8019D610(e->value84, 0xB)->positionA0);
            if (object != NULL) {
                object->flagsD0 |= 4;
            }
            break;
        case 4: {
            f32 baseY = 15.0f;

            fn_8019D6A4();
            v.x = 10.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + baseY;
            v.z = fn_8019D704() * (f32)i;
            object = fn_800C513C(0xE5, 2, &fn_8019D610(e->value84, 0xF)->positionA0);
            break;
        }
        case 5:
            fn_8019D6A4();
            v.x = 10.0f;
            v.y = 10.0f - (f32)(i * (fn_8019D630() & 3));
            v.z = fn_8019D704() * 5.0f;
            object = fn_800C513C(0xE5, 2, &fn_8019D610(e->value84, 0x12)->positionA0);
            if (object != NULL) {
                object->flagsD0 |= 4;
            }
            break;
        }
        if (object != NULL) {
            object->valueC4 = 0.97f;
            object->vector58.x = -v.x;
            object->vector58.y = v.y;
            object->vector58.z = v.z * 1.7f;
            object->value70 = -1.3f;
            object->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
        }
    }
    fn_80129E1C(e, 8, 0);
    fn_80129D10(0, 0x5C);
    v.x = 0.0f;
    v.y = 60.0f;
    v.z = 0.0f;
    fn_800A2080(e, &v);
    e->flags8C &= ~0x9000;
    e->flags7A8 |= 0x80000000;
    fn_8019BF80(10);
    linked = (LinkedObject *)e->owner1060;
    if (linked != NULL) {
        linked->position25C.x = linked->matrix[0][3];
        linked->position25C.y = linked->matrix[1][3];
        linked->position25C.z = linked->matrix[2][3];
        linked->position.x = linked->position25C.x;
        linked->position.y = linked->position25C.y;
        linked->position.z = linked->position25C.z;
        linked->rotation.x = 0.0f;
        linked->rotation.y = linked->rotation.y + e->transform.rotation.y - 1.5707964f;
        linked->rotation.z = 0.0f;
        fn_800EA618(linked->link250, NULL, -2);
    }
}
