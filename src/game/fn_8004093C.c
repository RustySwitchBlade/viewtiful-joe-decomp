#include "game.h"
#include "game_entity.h"
s32 fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
s32 fn_800FE808(GameEntity *, f32, f32);
s32 fn_80129E1C(GameEntity *, int, int);
int fn_8019D630(void);
s32 fn_800DD9A0(GameEntity *, void *);
s32 fn_800A26D0(GameEntity *);
s32 fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_8005D564(GameEntity *, int, int);
void fn_80018CF0(GameEntity *, int, int);
GameWorldObject *fn_800C513C(int, int, GameVec3 *);
void fn_800EA618(void *, GameEntity *, int);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, int e, f32 y, f32 z, u8 f,
                        u8 group);
void fn_800FE8C0(GameEntity *, int, int);
int fn_800C3358(void *, int);
void fn_8019CAC0(void *);
f32 cosf(f32);
f32 sinf(f32);
extern u8 lbl_80214510[];

/* The fields of a GameWorldObject from 0x114 to 0x12B, which are written through a pointer. */
typedef struct {
    GameVec3 position;
    u32 valueC;
    u8 kind10;
    u8 state11;
    u8 state12;
    u8 state13;
    f32 value14;
} ObjectBlock114;

void fn_8004093C(GameEntity *e) {
    f32 dt = *(f32 *)((u8 *)lbl_803381B0 + 0x52484);
    u8 state = e->state92;
    int flags;
    switch (state) {
    case 0:
        *(u8 *)((u8 *)e + 0x830) = 0;
        *(u16 *)((u8 *)e + 0xFB6) = 0;
        fn_800E348C(e, 0x26, 0, 0, 0);
        e->state7E7 = 1;
        if (*(f32 *)((u8 *)e + 0x70) < 1.5707964f) *(f32 *)((u8 *)e + 0x70) = 0.0f;
        else *(f32 *)((u8 *)e + 0x70) = 3.1415927f;
        *(f32 *)((u8 *)e + 0x7EC) = 11.0f;
        *(u32 *)((u8 *)e + 0x7E8) = 0x80000100;
        if (*(f32 *)((u8 *)e + 0x70) <= 1.5707964f) *(u32 *)((u8 *)e + 0x7E8) = 0x82000100;
        else *(u32 *)((u8 *)e + 0x7E8) = 0x81000100;
        *(f32 *)((u8 *)e + 0x7F0) = -6.0f;
        *(f32 *)((u8 *)e + 0xA4) = 0.0f;
        e->state92++;
    case 1:
        if (*(f32 *)((u8 *)e + 0x7EC) > 0.0f) *(f32 *)((u8 *)e + 0x7EC) = dt * 1.4f + *(f32 *)((u8 *)e + 0x7EC);
        else *(f32 *)((u8 *)e + 0x7EC) = dt * 1.5999999f + *(f32 *)((u8 *)e + 0x7EC);
        fn_800E36CC(e);
        fn_800FE808(e, *(f32 *)((u8 *)e + 0x7F0) * dt, *(f32 *)((u8 *)e + 0x70));
        *(f32 *)((u8 *)e + 0xA4) += dt;
        if (*(f32 *)((u8 *)e + 0xA4) > 20.0f) e->state92++;
        break;
    case 2:
        fn_800E348C(e, 0x17, 0, 0, 6);
        e->state92++;
    case 3:
        *(f32 *)((u8 *)e + 0x7EC) += dt * 1.4f;
        if (fn_800E36CC(e)) e->state92++;
        break;
    case 4:
        fn_800E348C(e, 0x18, 0, 0, 6);
        fn_80129E1C(e, 2, 0);
        fn_80129E1C(e, 0xD, 0);
        flags = fn_8019D630();
        if (flags & 1) fn_80129E1C(e, 0x10, 0);
        else fn_80129E1C(e, 0x12, 0);
        *(u32 *)((u8 *)e + 0x8C) &= ~0x8000;
        *(u8 *)((u8 *)e + 0x796) = 0;
        *(f32 *)((u8 *)e + 0x7F0) = 12.0f;
        e->state92++;
    case 5:
        if (*(u8 *)((u8 *)e + 0x796) == 0) fn_800DD9A0(e, (void *)lbl_80214510);
        else *(u32 *)((u8 *)e + 0x8C) |= 0x8000;
        fn_800FE808(e, *(f32 *)((u8 *)e + 0x7F0) * dt, *(f32 *)((u8 *)e + 0x70));
        fn_800E36CC(e);
        break;
    default:
        break;
    }
    if (*(f32 *)((u8 *)e + 0x64) <= *(f32 *)((u8 *)e + 0x2D4) && !e->state7E7 && *(f32 *)((u8 *)e + 0x7EC) <= 0.0f) {
        *(u8 *)((u8 *)e + 0x830) = 0;
        *(u32 *)((u8 *)e + 0x8C) |= 0x8000;
        if (*(u8 *)((u8 *)e + 0x1041) == 1) fn_800A26D0(e);
        fn_800FE8D8(e, 1, 1, 3, 0);
    }
}

/* State machine on state92. State 2 creates object 0x297; state 3 creates entities 0x16B017 and gives each
   one a position relative to lbl_802C6280, repeating until index9C reaches value9E; state 4 releases the object. */
void fn_80040C80(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *child;
    GameWorldObject *object;
    ObjectBlock114 *block;
    GameVec3 position;

    switch (e->state92) {
    case 0:
        if (e->transform.rotation.y < 1.5707964f) {
            e->state93 = 0;
            e->transform.rotation.y = 0.0f;
        } else {
            e->state93 = 1;
            e->transform.rotation.y = 3.1415927f;
        }
        fn_800E348C(e, e->state93 * 3 + 0x52, 0, 0, 0);
        e->flags8C |= 0x800000;
        if (e->state94 == 0x14) {
            fn_8005D564(e, 0, 0);
            e->flags17C = (e->flags17C & ~0x1000) | 0x800;
        } else {
            fn_80018CF0(e, 2, 0);
            e->flags17C = (e->flags17C | 0x4000) & ~0x8000;
        }
        e->count7D4 = 1;
        e->state92++;
    case 1:
        if (fn_800E36CC(e)) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, e->state93 * 3 + 0x53, 0, 1, 1);
        e->flags8C &= ~0x800000;
        position.x = -15.0f;
        position.y = 10.0f;
        position.z = 15.0f;
        object = fn_800C513C(0x297, 0x15, &position);
        if (object != NULL) {
            object->value238 = 40.0f;
            object->value9C = 0.1f;
            object->flags10C = 0x1040100;
            object->flagsD0 |= 4;
            block = (ObjectBlock114 *)&object->vector114;
            fn_800EA618(&object->unk258, e, 8);
            block->position.x = position.x;
            block->position.y = position.y;
            block->position.z = position.z;
            block->valueC = 8;
            block->kind10 = e->kind90;
            block->state11 = e->state91;
            block->state12 = e->state92;
            block->state13 = e->state93;
            block->value14 = 4.0f;
        }
        e->objectFE8 = object;
        e->index9C = 0;
        e->value9E = 4;
        e->countA0 = fn_8019D630() & 1;
        if (e->countA0 > 2) {
            e->countA0 = 0;
        }
        e->state92++;
    case 3:
        if (fn_800E36CC(e)) {
            fn_80129E1C(e, 0x1E, 0);
            e->value7C8 = 0.0f;
            if (e->index9C < e->value9E) {
                child = fn_8009F3C4(-1, 0x16B017, 0x62, e->countA0, 0.0f, 0xFF, 0.0f, 0x202,
                                    e->transform.position.y + 130.0f, e->transform.position.z, e->value831,
                                    e->group794);
                if (child != NULL) {
                    child->alpha277 = 0;
                    switch (child->state95) {
                    case 0:
                    case 2:
                        child->target7B8.x = 0.0f;
                        child->target7B8.y = player->referenceY + 350.0f;
                        child->target7B8.z = player->transform.position.z - 340.0f + e->index9C * 170.0f;
                        child->state95 = 0;
                        fn_800FE8C0(child, 1, 0);
                        break;
                    case 1:
                        child->target7B8.x = 0.0f;
                        child->target7B8.y = player->referenceY + 40.0f + e->index9C * 140.0f;
                        if (player->transform.position.z > e->transform.position.z) {
                            child->target7B8.z = player->transform.position.z + 400.0f;
                        } else {
                            child->target7B8.z = player->transform.position.z - 400.0f;
                        }
                        break;
                    default:
                        e->state95 = 2;
                        child->target7B8.x = 0.0f;
                        child->target7B8.y = cosf(e->index9C * 1.2566371f) * 270.0f + player->referenceY + 150.0f;
                        child->target7B8.z = sinf(e->index9C * 1.2566371f) * 270.0f + player->transform.position.z;
                        child->value7C4 = 0.0f;
                        child->value7C8 = player->transform.position.y;
                        child->value7CC = player->transform.position.z;
                        break;
                    }
                }
                if (e->countA0 == 2) {
                    child = fn_8009F3C4(-1, 0x16B017, 0x62, 2, 0.0f, 0xFF, 0.0f, 0x202,
                                        e->transform.position.y + 130.0f, e->transform.position.z, e->value831,
                                        e->group794);
                    if (child != NULL) {
                        child->alpha277 = 0;
                        switch (child->state95) {
                        case 0:
                            child->target7B8.x = 0.0f;
                            child->target7B8.y = player->referenceY + 390.0f;
                            child->target7B8.z = player->transform.position.z - 340.0f + e->index9C * 170.0f;
                            break;
                        case 1:
                        case 2:
                            child->target7B8.x = 0.0f;
                            child->target7B8.y = player->referenceY + 40.0f + e->index9C * 140.0f;
                            if (player->transform.position.z > e->transform.position.z) {
                                child->target7B8.z = player->transform.position.z + 400.0f;
                            } else {
                                child->target7B8.z = player->transform.position.z - 400.0f;
                            }
                            child->state95 = 1;
                            fn_800FE8C0(child, 1, 1);
                            break;
                        default:
                            e->state95 = 2;
                            child->target7B8.x = 0.0f;
                            child->target7B8.y =
                                cosf(e->index9C * 1.2566371f) * 270.0f + player->referenceY + 150.0f;
                            child->target7B8.z =
                                sinf(e->index9C * 1.2566371f) * 270.0f + player->transform.position.z;
                            child->value7C4 = 0.0f;
                            child->value7C8 = player->transform.position.y;
                            child->value7CC = player->transform.position.z;
                            break;
                        }
                    }
                }
            }
            if (e->index9C >= e->value9E) {
                e->state92++;
            }
            e->index9C++;
        }
        break;
    case 4:
        fn_800E348C(e, e->state93 * 3 + 0x54, 0, 1, 1);
        object = e->objectFE8;
        if (object != NULL && fn_800C3358(object, 0x297)) {
            fn_8019CAC0(object);
        }
        e->objectFE8 = NULL;
        e->state92++;
    case 5:
        if (fn_800E36CC(e)) {
            fn_800FE8D8(e, 1, 1, 3, 0);
        }
        break;
    }
}
