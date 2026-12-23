#include "game.h"
#include "game_entity.h"

/* The part of the entity at 0x5E8, addressed through its own pointer. */
typedef struct {
    u8 pad0[0x100];
    s16 value100;
} EntityPart;

/* Fields that game_entity.h types or names differently, or had no name for (value218 is there now). */
typedef struct {
    u8 pad0[0x218];
    f32 value218;
    u8 pad21C[0x250 - 0x21C];
    GameEntity *link250;
    u8 pad254[0x5E8 - 0x254];
    EntityPart part5E8;
    u8 pad6EC[0x1060 - 0x6EC];
    GameEntity *links1060[5]; /* 0x1060-0x1070 */
} EntityExtra;
#define EX(e) ((EntityExtra *)(e))

void *memset();
void fn_800DD9A0(GameEntity *e, void *table);
void fn_800FE808(GameEntity *e, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *e, int a, int b);
void fn_800FE8D8(GameEntity *e, int a, int b, int c, int d);
void fn_80129D10(int a, int b);
s32 fn_80189E50(s32 a, void *position);
f32 fn_8019D704(void);
f64 fn_801B527C(f64 angle);
extern u8 lbl_802195EC[];
extern u8 lbl_80219624[];
extern u8 lbl_8021965C[];

/* Entry 1 of the handler table lbl_80219694. Steps through state91 and state92, then passes offset268.z
   times the frame step and the y rotation of link250 to fn_800FE808. */
void fn_8007152C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameVec3 v;
    EntityPart *part;
    GameEntity *player;
    GameEntity *other;
    s32 inRange;
    s32 playerInRange;
    f64 angle;
    s8 i;

    memset(&v, 0, sizeof(v));
    part = &EX(e)->part5E8;
    player = &lbl_802C6280;
    inRange = 0;
    playerInRange = 0;
    switch (e->state91) {
    case 0:
        e->offset268.z = 0.0f;
        break;
    case 1:
        switch (e->state92) {
        case 0:
            e->state92++;
            break;
        case 1:
            e->flags8C &= ~0x800000;
            EX(e)->links1060[0]->flags8C &= ~0x800000;
            EX(EX(e)->links1060[0])->value218 = 0.05f;
            e->state92 = 2;
            break;
        case 2:
            fn_800DD9A0(e, lbl_802195EC);
            fn_800DD9A0(e, lbl_80219624);
            fn_800DD9A0(e, lbl_8021965C);
            e->offset268.z += dt * 0.5f;
            if (e->offset268.z > 5.0f) {
                e->offset268.z = 5.0f;
            }
            v.x = fn_8019D704();
            v.y = fn_8019D704();
            v.z = fn_8019D704();
            e->transform.position = v;
            if (part->value100 != 0) {
                inRange = 1;
            }
            for (other = lbl_803381B0->entityListC78; other != NULL; other = other->next784) {
                if (other->state94 == 0x2A && other->flags98 != e->flags98) {
                    v.z = EX(e)->link250->transform.position.z - EX(other)->link250->transform.position.z;
                    if (e->state95 == 1 && v.z > -800.0f && v.z < 0.0f) {
                        inRange = 1;
                    }
                    if (e->state95 == 2 && v.z < 800.0f && v.z > 0.0f) {
                        inRange = 1;
                    }
                }
            }
            if (inRange) {
                e->index9C = 0;
                e->value9E = 10;
                fn_800FE8C0(e, 1, 2);
            }
            v.z = EX(e)->link250->transform.position.z - player->transform.position.z;
            if (e->state95 == 1 && v.z > -800.0f && v.z < 0.0f) {
                playerInRange = 1;
            }
            if (e->state95 == 2 && v.z < 800.0f && v.z > 0.0f) {
                playerInRange = 1;
            }
            if (++e->countA2 > 20) {
                if (playerInRange) {
                    fn_80129D10(1, 9);
                }
                e->countA2 = 0;
            }
            if (e->state95 == 2 && fn_80189E50(0x18, &EX(e)->link250->vector19C)) {
                e->flagsA14 |= 0x80000000;
            }
            if (e->state95 == 1 && EX(e)->link250->position184.z > 7800.0f) {
                e->flagsA14 |= 0x80000000;
            }
            if (e->flagsA14 & 0x80000000) {
                if (e->state95 == 2) {
                    e->flags7A8 |= 1;
                    if (EX(e)->link250->transform.rotation.y < 3.926991f) {
                        EX(e)->link250->transform.rotation.y += dt * 0.017453292f;
                    }
                }
                if (e->alpha277 > 1) {
                    e->flags8C |= 0x10;
                    if (e->state95 == 2) {
                        e->alpha277 = EX(e)->link250->position184.x / 3.0f + 255.0f;
                    }
                    if (e->state95 == 1) {
                        e->alpha277 -= 2;
                    }
                    if (e->alpha277 <= 2) {
                        e->alpha277 = 0;
                    }
                    for (i = 0; i < 4; i++) {
                        EX(e)->links1060[i + 1]->flags8C |= 0x10;
                        EX(e)->links1060[i + 1]->alpha277 = e->alpha277;
                    }
                }
            }
            if (lbl_803381B0->modeC8C == 1 && lbl_803381B0->padC8D[0] == 0) { /* bytes 0xC8C and 0xC8D */
                if (e->state95 == 1) {
                    if (fn_80189E50(2, &EX(e)->link250->vector19C)) {
                        e->flags7A8 |= 0x80000000;
                    }
                } else if (e->state95 == 2) {
                    if (fn_80189E50(1, &EX(e)->link250->vector19C)
                        || (EX(e)->link250->transform.position.x < 0.0f ? -EX(e)->link250->transform.position.x
                                                                       : EX(e)->link250->transform.position.x) > 800.0f) {
                        e->flags7A8 |= 0x80000000;
                    }
                }
            }
            break;
        }
        break;
    case 2:
        switch (e->state92) {
        case 0:
            e->state92++;
            break;
        case 1:
            angle = e->transform.rotation.x;
            e->transform.rotation.x = angle + fn_801B527C(e->index9C * 3.1415927f / 180.0f) * 0.008f;
            e->index9C += e->value9E;
            if (e->index9C > 360) {
                e->index9C -= 360;
                e->value9E += 10;
                if (e->value9E >= 30) {
                    e->transform.rotation.x = 0.0f;
                    fn_800FE8D8(e, 1, 1, 2, 0);
                }
            }
            e->offset268.z -= dt * 0.16666667f;
            if (e->offset268.z < 0.0f) {
                e->offset268.z = 0.0f;
            }
            break;
        }
        break;
    }
    v = e->offset268;
    v.z = e->offset268.z * dt;
    fn_800FE808(EX(e)->link250, v.z, EX(e)->link250->transform.rotation.y);
}
