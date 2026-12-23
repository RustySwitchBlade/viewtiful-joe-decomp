#include "game.h"

/* These five functions share this file: their constants run back to back in the original
   (0x801FD628..0x801FD684), and the pool holds a double. */

typedef struct HitSource {
    u8 pad0[0x28];
    GameEntity *entity28;
    u8 pad2C[0x94 - 0x2C];
    u8 value94;
} HitSource;

typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

extern u8 lbl_8021B184[], lbl_8021B1BC[], lbl_8021B1F4[];
extern void (*lbl_8021B264[])(GameEntity *);

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800A28EC(GameEntity *, int);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800DD4C4(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8019C5C0(GameEntity *);

/* Per-frame update: calls fn_800FE8C0 when the block at 0x5E8 has a count, lowers value7EC and moves position.y by
   it, keeps position.y at least valueA4 above referenceY, then calls the handler for kind90. */
void fn_80085064(GameEntity *e) {
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    f32 step = lbl_803381B0->value52484;

    if (hit->count102 > 0) {
        *(GameVec3 *)&e->value7AC = hit->sourceC0->entity28->position184;
        e->countA2 = hit->sourceC0->value94;
        fn_800FE8C0(e, 2, 0);
    }
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            e->value7EC -= step * 1.8f;
            if (e->value7EC < -22.0f) {
                e->value7EC = -22.0f;
            }
            e->transform.position.y += e->value7EC * step;
        }
        if (e->referenceY <= -32000.0f) {
            e->referenceY = 0.0f;
        }
        if (e->transform.position.y < e->referenceY + e->valueA4) {
            e->value260 = e->referenceY + e->valueA4;
            e->transform.position.y = e->referenceY + e->valueA4;
            e->flags7E8 = 0;
            e->value7EC = e->valueA8 = e->valueA8 * 0.5f;
            e->speed7F0 = 0.0f;
            e->state7E7 = 0;
        }
        lbl_8021B264[e->kind90](e);
        if (e->flags7A8 & 1) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_8019C5C0(e);
    } else {
        if (!(e->flags7A8 & 0x10)) {
            fn_800DD9A0(e, lbl_8021B184);
        }
        fn_800DD4C4(e);
    }
}

/* Sets the entity up and moves kind90 on by one. */
void fn_8008525C(GameEntity *e) {
    e->flags8C &= ~0x700;
    e->flags8C |= 0x200000;
    e->valueA4 = 40.0f;
    fn_800DD9A0(e, lbl_8021B1BC);
    fn_800DD9A0(e, lbl_8021B1F4);
    e->valueFAC = 200;
    e->transform.rotation.x = 0.0f;
    e->state830 = 0;
    e->flags7A8 = 1;
    e->kind90++;
}

/* Lowers offset268.z by 0.3, not below 0, and moves position.z by it. */
void fn_800852EC(GameEntity *e) {
    e->flags7A8 &= ~0x10;
    e->offset268.z -= 0.3f;
    if (e->offset268.z < 0.0f) {
        e->offset268.z = 0.0f;
    }
    e->transform.position.z += e->offset268.z;
}

/* Steps by state92: 0 raises the entity and picks the direction in index9C from which side of value7B4 it is on;
   1 moves it that way by offset268.z, turning rotation.x with it, until offset268.z has run down; 2 calls
   fn_800FE8C0. */
void fn_80085334(GameEntity *e) {
    e->flags7A8 |= 0x10;
    switch (e->state92) {
    case 0:
        e->valueFAC -= 100;
        e->offset268.z = 15.0f;
        e->valueA4 = 40.0f;
        e->value260 = e->referenceY + 40.0f;
        e->transform.position.y = e->referenceY + 40.0f;
        e->valueA8 = 20.0f;
        e->value7EC += 20.0f;
        if (e->transform.position.z > e->value7B4) {
            e->index9C = 1;
        } else {
            e->index9C = -1;
        }
        if (e->countA2 == 0x2A) {
            e->index9C *= -1;
        }
        e->state92++;
        break;
    case 1:
        e->offset268.z -= 0.25f;
        if (e->offset268.z < 0.0f) {
            e->state92++;
        }
        e->transform.position.z += e->offset268.z * e->index9C;
        e->transform.rotation.x += 2.0f * e->offset268.z * 3.1415927f / 180.0f * e->index9C;
        if (e->offset268.z < 8.0f) {
            if (e->transform.rotation.x * 180.0f / 3.1415927f > 0.0f) {
                e->transform.rotation.x = 0.0f;
            } else if (e->transform.rotation.x * 180.0f / 3.1415927f < 0.0f) {
                e->transform.rotation.x = -0.0f;
            }
        }
        if (e->transform.rotation.x * 180.0f / 3.1415927f > 180.0f) {
            e->transform.rotation.x -= 3.1415927f;
        }
        if (e->transform.rotation.x * 180.0f / 3.1415927f < -180.0f) {
            e->transform.rotation.x += 3.1415927f;
        }
        break;
    case 2:
        e->offset268.z = 0.0f;
        e->transform.rotation.x = e->index9C * 0.0f;
        fn_800FE8C0(e, 1, 0);
        break;
    }
}

/* While state91 is 0, spawns object 0x126 at the point fn_800067D0 gives; then sets the top bit of flags7A8. */
void fn_80085580(GameEntity *e) {
    GameVec3 position;
    GameWorldObject *spawned;

    if (e->state91 == 0) {
        fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL, &position,
                    NULL, 0);
        spawned = fn_800C513C(0x126, 1, &position);
        if (spawned != NULL) {
            spawned->value9C = 0.4f;
            spawned->position90.z = 1.0f;
        }
    }
    e->flags7A8 |= 0x80000000;
}
