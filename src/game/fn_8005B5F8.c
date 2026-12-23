/* fn_8005B5F8, fn_8005B8BC and fn_8005BA48. Their pools run back to back (0x801FAE30..
   0x801FAED0) with no padding between, so they share this unit. fn_8005B8BC and fn_8005BA48
   are entries 0x1F and 0x20 of the state91 table lbl_8021405C. */
#include "game.h"
#include "game_entity.h"

s32 fn_800E36CC(GameEntity*);
s32 fn_800FE8C0(GameEntity*, s32, s32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
extern void (*lbl_80217BE0[])(GameEntity*, s32, f32);

#define HALF_PI 1.5707964f

/* Sets the state bytes 0x90-0x93 from where the player and the entity are. Returns 0 if they are
   left alone, 2 after fn_800FE8C0 and 1 after fn_800FE8D8. A nonzero skip leaves out the
   heightA94 test. */
s32 fn_8005B5F8(GameEntity *e, int skip) {
    GameEntity *player = &lbl_802C6280;
    f32 height;

    if (player->transform.position.y >= e->transform.position.y + 200.0f) {
        if (skip == 0) {
            height = e->heightA94;
            if (height > e->transform.position.y && height < e->limit2E0 && height == player->referenceY) {
                fn_800FE8D8(e, 1, 0x14, 0, 1);
                return 1;
            }
        }
        height = e->heightA50;
        if (height > e->transform.position.y && height < e->limit2E0 && height != e->referenceY &&
            height > e->referenceY + 150.0f) {
            fn_800FE8D8(e, 1, 0x14, 0, 0);
            return 1;
        }
    } else if (player->transform.position.y <= e->transform.position.y - 100.0f &&
               (e->flags2FC & 0xFF000000) == 0x7F000000) {
        fn_800FE8C0(e, 1, 0x15);
        return 2;
    }
    height = e->valueAD8;
    if (height <= e->referenceY + 110.0f && height >= e->referenceY + 50.0f) {
        if (e->transform.rotation.y < HALF_PI) {
            if (player->transform.position.z > e->transform.position.z) {
                if (e->state94 == 0x14) {
                    e->countA2++;
                }
                if (e->countA2 > 2) {
                    fn_800FE8D8(e, 1, 1, 7, 0);
                } else {
                    fn_800FE8D8(e, 1, 1, 4, 0);
                }
                return 1;
            }
        } else if (player->transform.position.z < e->transform.position.z) {
            if (e->state94 == 0x14) {
                e->countA2++;
            }
            if (e->countA2 > 2) {
                fn_800FE8D8(e, 1, 1, 7, 0);
            } else {
                fn_800FE8D8(e, 1, 1, 4, 0);
            }
            return 1;
        }
    }
    height = e->heightA50;
    if (height > e->transform.position.y && height < e->limit2E0 &&
        height != e->referenceY && e->referenceY + 150.0f < height &&
        height < e->referenceY + 250.0f && e->referenceY - 60.0f <= player->referenceY &&
        player->referenceY <= e->referenceY + 60.0f &&
        (e->valueAD4 != 0.0f || e->valueADC != 0)) {
        fn_800FE8D8(e, 1, 0x14, 0, 0);
        return 1;
    }
    return 0;
}

void fn_8005B8BC(GameEntity* e) {
    GameEntity* player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    f32 y;
    f32 distance;
    s32 inside;

    if ((s32)lbl_803381B0->flagsAAC < 0) {
        if (e->transform.position.y < (*(f32*)((u8*)player + 0x28D0) + 50.0f) &&
            e->transform.position.y > (*(f32*)((u8*)player + 0x28D0) - 50.0f) &&
            *(u8*)((u8*)e + 0x1043) == *(u8*)((u8*)player + 0x28E5) &&
            *(u8*)((u8*)e + 0x1042) < *(u8*)((u8*)player + 0x28E4)) {
            fn_800E36CC(e);
            fn_800FE8C0(e, 1, 5);
            return;
        }
    }
    if (e->transform.position.y > *(f32*)((u8*)e + 0x2D4) + 20.0f && e->state7E7 == 0) {
        fn_800FE8C0(e, 1, 8);
        return;
    }
    y = e->transform.position.y;
    distance = e->transform.position.z - player->transform.position.z;
    if (distance < 0.0f) {
        distance = -distance;
    }
    inside = 1;
    if ((player->transform.position.y - 101.0f) > y) {
        inside = 0;
    }
    if ((player->transform.position.y + 101.0f) < y) {
        inside = 0;
    }
    if ((lbl_803381B0->flagsAA8 & 0x40000000) != 0) {
        e->value7C4 = 0.0f;
    }
    lbl_80217BE0[e->state92](e, inside, distance);
    if (e->state92 == 3) {
        e->value7C4 -= dt;
    }
}

#define PI 3.1415927f
#define TAU 6.2831855f

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

#define GAME lbl_803381B0
#define PLAYER ((GameEntity *)&lbl_802C6280)

/* A grab-table entry: eight bytes, the second the frame the hold ends on. */
typedef struct {
    u8 frame0;
    u8 frame1;
    u8 byte2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

/* The owner record a world object keeps at 0x114: the owner's position and its kind and state
   bytes at the time it was made. */
typedef struct {
    GameVec3 position;
    u32 value;
    u8 kind;
    u8 state;
    u8 sub;
    u8 sub2;
    f32 size;
} OwnerLink;

extern GrabEntry lbl_80217C40[];
extern u8 lbl_80217D28[];
extern u8 lbl_80217E40[];

u32 fn_8019D630(void);
f32 fn_8019D704(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
void fn_800A23F8(GameEntity *, void (*)(GameEntity *), int, int, f32);
void fn_80012E44(GameEntity *);
void fn_8005D564(GameEntity *, int, int);
int fn_800E36CC(GameEntity *);
GameWorldObject *fn_800C513C(int, int, GameVec3 *);
void fn_800EA618(void *, GameEntity *, int);
int fn_800C3358(GameWorldObject *, int);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800A26D0(GameEntity *);
void fn_800A1780(GameEntity *, const GameVec3 *, f32);
void fn_800FE664(GameEntity *, const GrabEntry *);
int fn_800FE6DC(GameEntity *, const GrabEntry *, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800E9668(GameTransform *, const GameVec3 *);


/* One step of the chase toward a z target: a tenth of the distance, scaled by the speed. */
#define CHASE_Z(target, slow) \
    e->transform.position.z += ((target) - e->transform.position.z) / 10.0f * e->valueA4 slow;

#define BOOSTED (GAME->flagsAA4 & 0x40000000)

/* A flying enemy's state machine: calls out and picks a hold (0), spawns the prop it rides
   (2), fades in (3), drops the prop (4), chases the player in the air (5), fades out and
   dives (6), then holds the player (7, 8). */
void fn_8005BA48(GameEntity *e) {
    GameVec3 v;
    GameEntity *p = PLAYER;
    f32 step = GAME->value52484;
    GameWorldObject *o;
    OwnerLink *l;
    s32 r;

    if (p->transform.position.y > e->transform.position.y) {
        e->value7EC = step * 1.8f;
    }
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x41, 0, 4, 4);
        r = fn_8019D630() & 3;
        switch (r) {
        case 0:
            fn_80129E1C(e, 0x3C, 0);
            break;
        case 1:
            fn_80129E1C(e, 0x43, 0);
            break;
        case 2:
            fn_80129E1C(e, 0x41, 0);
            break;
        case 3:
            fn_80129E1C(e, 0x3C, 0);
            break;
        }
        if (p->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        e->countFB4 = 0;
        e->value796 = 0;
        e->state93 = fn_8019D630() & 3;
        fn_800A23F8(e, fn_80012E44, 0x2EE0, 0, 4.0f);
        e->flags7A8 |= 0x1000;
        fn_8005D564(e, 1, 1);
        e->flags7A8 |= 0x40;
        e->value7C4 = fn_8019D704() * 30.0f + 70.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x42, 0, 1, 4);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        o = fn_800C513C(0x123, 0x15, &v);
        if (o != NULL) {
            o->value238 = 40.0f;
            o->position90.z = 3.0f;
            o->flags10C = 0x01040100;
            fn_800EA618(&o->unk258, e, 0);
            l = (OwnerLink *)&o->vector114;
            l->position.x = v.x;
            l->position.y = v.y;
            l->position.z = v.z;
            l->value = 0;
            l->kind = e->kind90;
            l->state = e->state91;
            l->sub = e->state92;
            l->sub2 = e->state93;
            l->size = o->position90.z;
        }
        e->objectFE0 = o;
        fn_80129E1C(e, 0x2E, 0);
        e->index9C = 0;
        e->state92++;
    case 3:
        if (BOOSTED) {
            e->flags8C &= ~0x10;
            e->alpha277 = 0xFF;
            e->flags7A8 &= ~0x10;
            e->flags8C |= 0x700;
        } else {
            e->flags8C |= 0x10;
            e->alpha277 = 0xB4;
            e->flags7A8 |= 0x10;
            e->flags8C &= ~0x700;
        }
        if (fn_800E36CC(e) != 0) {
            e->index9C++;
            if (e->index9C > 2) {
                e->state92++;
            } else {
                fn_80129E1C(e, 0x2F, 0);
            }
        }
        if (e->heightA50 >= e->transform.position.y || (e->flags174 & 0x20)) {
            e->transform.position.y += step * 10.0f;
        }
        break;
    case 4:
        e->flags8C |= 0x10;
        e->flags8C &= ~0x700;
        e->flags8C &= ~0x4;
        e->alpha277 = 0xFF;
        e->flags7A8 &= ~0x10;
        o = e->objectFE0;
        if (o != NULL && fn_800C3358(o, 0x123) != 0) {
            o->valueC4 = 0.8f;
            o->flags10C = 0x01040100;
            o->valueD4 = 0;
            o->flagsD0 &= ~0x3000;
            fn_800EA618(&o->unk258, NULL, 0);
            o->valueA4 = 3;
            o->valueA0 = 0.9f;
        }
        e->objectFE0 = NULL;
        fn_8005D564(e, 0, 0);
        e->valueA4 = 0.0f;
        e->valueA8 = 10.0f;
        e->state92++;
    case 5:
        fn_800E36CC(e);
        if (BOOSTED && GAME->value52453 != 0) {
            e->flags8C &= ~0x10;
            e->flags8C |= 0x704;
            e->alpha277 = 0xFF;
            e->transform.rotation.y += fn_800E9358(&e->transform.position, &p->transform.position, e->transform.rotation.y, step * 0.10471976f * 20.0f);
            WRAP(e->transform.rotation.y)
            e->transform.position.x += (p->transform.position.x - e->transform.position.x) / 10.0f * e->valueA4 / 10.0f;
            e->transform.position.y += (p->transform.position.y - e->transform.position.y) / 10.0f * e->valueA4 / 10.0f;
            if (p->transform.position.y < e->transform.position.y) {
                if (p->transform.position.z > e->transform.position.z) {
                    CHASE_Z(p->transform.position.z - 20.0f, / 10.0f)
                } else {
                    CHASE_Z(p->transform.position.z + 20.0f, / 10.0f)
                }
            } else {
                if (p->transform.position.z > e->transform.position.z) {
                    CHASE_Z(p->transform.position.z - 45.0f, / 10.0f)
                } else {
                    CHASE_Z(p->transform.position.z + 45.0f, / 10.0f)
                }
            }
            e->valueA4 += step * 0.5f;
            e->valueA8 += step;
            if (e->valueA8 >= 4.0f) {
                fn_8009F3C4(-1, 0x16B017, 0xFA, 0, e->transform.rotation.y, 0xFF, e->value25C, e->value260, e->value264, 0x202, e->value831, e->group794);
                e->valueA8 = 0.0f;
            }
        } else {
            e->flags8C |= 0x10;
            e->flags8C &= ~0x700;
            e->alpha277 -= 0x1E;
            if (e->alpha277 <= 0x1E) {
                e->flags8C &= ~0x4;
            }
            e->transform.rotation.y += fn_800E9358(&e->transform.position, &p->transform.position, e->transform.rotation.y, step * 0.10471976f * 10.0f);
            WRAP(e->transform.rotation.y)
            e->transform.position.x += (p->transform.position.x - e->transform.position.x) / 10.0f * e->valueA4;
            e->transform.position.y += (p->transform.position.y - e->transform.position.y) / 10.0f * e->valueA4;
            if (p->transform.position.y < e->transform.position.y) {
                if (p->transform.position.z > e->transform.position.z) {
                    CHASE_Z(p->transform.position.z - 25.0f, )
                } else {
                    CHASE_Z(p->transform.position.z + 25.0f, )
                }
            } else {
                if (p->transform.position.z > e->transform.position.z) {
                    CHASE_Z(p->transform.position.z - 65.0f, )
                } else {
                    CHASE_Z(p->transform.position.z + 65.0f, )
                }
            }
            e->valueA4 += step;
        }
        if (e->heightA50 >= e->transform.position.y || (e->flags174 & 0x20)) {
            e->transform.position.y += step * 10.0f;
        }
        if (e->transform.position.y < e->referenceY) {
            e->transform.position.y = e->referenceY;
        }
        if (e->valueA4 >= 10.0f) {
            e->flags7A8 &= ~0x1000;
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            e->alpha277 = 0x28;
            e->state92++;
        }
        break;
    case 6:
        e->flags8C |= 4;
        if (e->alpha277 <= 0xD6) {
            e->alpha277 += 0x28;
            break;
        }
        e->flags8C &= ~0x10;
        e->flags8C |= 0x704;
        e->alpha277 = 0xFF;
        if (p->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        if (e->referenceY + 20.0f < e->transform.position.y) {
            e->state92++;
            break;
        }
        e->flags7A8 &= ~0x40;
        if (fn_8019D630() & 1) {
            e->state93 = 1;
        } else {
            e->state93 = 2;
        }
        fn_800FE8D8(e, 1, 0x21, 2, e->state93);
        if (BOOSTED && GAME->value52453 != 0) {
            v.x = 0.0f;
            if (e->state93 & 1) {
                v.y = 100.0f;
            } else {
                v.y = 30.0f;
            }
            if (e->angle2EC > PI / 2) {
                v.z = -120.0f;
            } else {
                v.z = 120.0f;
            }
            fn_800A1780(e, &v, 1.1f);
        }
        break;
    case 7:
        fn_80129E1C(e, 0x34, 0);
        if (e->angle2EC < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->flag7D0++;
        fn_800FE664(e, lbl_80217C40);
        e->countFB4 = 0;
        e->value796 = 0;
        fn_8005D564(e, 1, 1);
        e->state92++;
    case 8:
        if (fn_800FE6DC(e, lbl_80217C40, e->value796) != 0) {
            fn_800DD9A0(e, lbl_80217D28);
            fn_800DD9A0(e, lbl_80217E40);
        }
        if ((f32)(s32)((u8 *)lbl_80217C40)[1] < e->valueF4) {
            e->state830 = 0;
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            e->value796 = 0;
            e->flags7A8 &= ~0x10;
            fn_8005D564(e, 0, 0);
            e->flags7A8 &= ~0x100;
            e->timer7DC = 0.0f;
            fn_800FE8D8(e, 1, 8, 1, 8);
        }
        if (e->value796 == 0) {
            e->value7EC = p->value7EC;
        }
        break;
    }
}
