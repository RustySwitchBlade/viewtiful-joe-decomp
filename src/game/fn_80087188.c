#include "game.h"
#include "game_entity.h"

typedef struct {
    s32 id;
    GameVec3 offset;
    GameVec3 rotation;
    f32 width;
    f32 height;
    f32 value24;
    s32 value28;
    u8 value2C;
    s8 group2D;
    s8 part2E;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    s32 value34;
} HitDesc;

/* Entity fields that GameEntity does not have yet. */
typedef struct {
    u8 pad0[0x795];
    s8 group795;
    u8 pad796[0xFB8 - 0x796];
    GameWorldObject *objectFB8;
} EntityExtra;

typedef struct {
    u32 flags0;
    GameVec3 offset;
    u8 pad10[0x28 - 0x10];
    u8 link28[4];
} TargetPart;

typedef struct {
    u8 pad0[0x1E0];
    TargetPart part1E0;
} Target1DDC;

/* A Game field that Game does not have yet. */
typedef struct {
    u8 pad0[0x1DDC];
    Target1DDC *target1DDC;
} GameExtra;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800A3F44(GameEntity *entity, s32);
void fn_800DD9A0(GameEntity *entity, void *desc);
void fn_800EA618(void *link, GameEntity *entity, int mode);
void fn_800FE8C0(GameEntity *entity, int a, int b);
void fn_801208B0(void *handle);
int fn_80129E1C(GameEntity *entity, int sound, int b);
s32 fn_8012A0C4(u16, s32);
void fn_8018A990(s32);
void fn_8019BF80(int);
f32 fn_8019D6A4(void);
extern f32 lbl_80338134;

/*
 * State handler, by state91, that does nothing while state95 is 0. 0: sets valueA4 and saves the position. 1: counts
 * valueA4 down, or raises valueA8 and value7EC while 0x40000000 is set in flagsAA4. 2: changes value7EC until the
 * entity is at most 600 above referenceY. 3: puts back x and z and starts again at 0. The code after the switch runs in
 * every state.
 */
void fn_80087188(GameEntity *entity) {
    HitDesc hit = {
        -1, { 0.0f, -580.0f, -250.0f }, { 0.0f, 0.0f, 0.0f }, 50.0f, 50.0f, 50.0f, 0x801, 0, 0, 0, 0, 10, { 0, 0, 0 }, 4
    };
    GameWorldObject *object = ((EntityExtra *)entity)->objectFB8;
    TargetPart *part = &((GameExtra *)lbl_803381B0)->target1DDC->part1E0;
    s16 i;

    if (entity->state95 == 0) {
        return;
    }
    switch (entity->state91) {
    case 0:
        entity->valueA8 = 0.0f;
        entity->valueA4 = fn_8019D6A4() * 240.0f + 70.0f;
        *(GameVec3 *)&entity->value7AC = entity->transform.position;
        if (part->flags0 & 1) {
            part->offset.x = 0.0f;
            part->offset.y = 600.0f;
            part->offset.z = 0.0f;
            fn_800EA618(part->link28, entity, 0);
        }
        entity->state91++;
        break;
    case 1:
        if (lbl_803381B0->flagsAA4 & 0x20000000) {
            object = fn_800C503C(0x141, 0x33, entity->value84, 0);
            if (object != NULL) {
                object->position.y = -640.0f;
                object->valueD4 = -1;
                object->flagsD0 |= 0x100000;
                object->value9C = 0.5f;
            }
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            if (entity->handle800 == NULL) {
                entity->handle800 = (void *)fn_80129E1C(entity, 0, 0);
            }
            entity->valueA8 += lbl_80338134 * 1.2f;
            if (entity->valueA8 > 70.0f) {
                entity->valueA8 = 70.0f;
            }
            if (entity->transform.position.y < -7720.0f) {
                entity->value7EC += lbl_80338134 * 1.9f;
            } else {
                entity->value7EC += lbl_80338134 * 1.7099999f;
            }
        } else {
            entity->valueA4 -= lbl_80338134;
        }
        if (entity->valueA4 < 0.0f || (lbl_803381B0->flagsAA4 & 0x10000000)) {
            if (entity->handle800 != NULL) {
                fn_801208B0(entity->handle800);
                entity->handle800 = NULL;
            }
            if (entity->valueA8 != 0.0f) {
                fn_80129E1C(entity, 2, 0);
            } else {
                fn_80129E1C(entity, 1, 0);
            }
            entity->state91 = 2;
            entity->value7EC = 20.0f;
        } else {
            object->position90.z = entity->valueA8 / 70.0f * 5.0f + 1.0f;
        }
        break;
    case 2:
        if (fn_8012A0C4(((EntityExtra *)entity)->group795, 3) == 0) {
            fn_80129E1C(entity, 3, 0);
        }
        if (fn_8012A0C4(((EntityExtra *)entity)->group795, 4) == 0) {
            fn_80129E1C(entity, 4, 0);
        }
        if (entity->value7EC < 0.0f) {
            entity->value7EC -= lbl_80338134 * 0.9f;
            for (i = 0; i < 4; i++) {
                hit.offset.z += 100.0f;
                fn_800DD9A0(entity, &hit);
            }
            object->position90.z -= 0.1f;
            if (object->position90.z < 1.0f) {
                object->position90.z = 1.0f;
            }
        } else {
            entity->value7EC = entity->value7EC + lbl_80338134 * 1.4f + entity->valueA8 / 70.0f * 0.32f * lbl_80338134;
        }
        if (entity->transform.position.y <= entity->referenceY + 600.0f) {
            entity->state91++;
        }
        break;
    case 3:
        fn_80129E1C(entity, 5, 0);
        fn_80005378(2, 30, 20.0f);
        entity->transform.position.x = entity->value7AC;
        entity->transform.position.z = entity->value7B4;
        entity->state91 = 0;
        break;
    }
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && (lbl_803381B0->flagsAB0 & 0x04000000)) {
        lbl_803381B0->flagsA78 |= 0x400000;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(600.0f, entity->transform.position.y - entity->angle7B0 + -8450.0f, -84.0f, 0.67f, 11.76f, 550.0f);
        lbl_803381B0->value1BFC = 0.2f;
        lbl_803381B0->value1C00 = 0.2f;
        lbl_803381B0->flagsA78 |= 0x08000000;
        entity->flagsA14 |= 0x80000000;
        lbl_803381B0->flagsA78 |= 0x800000;
    } else if (entity->flagsA14 & 0x80000000) {
        fn_8018A990(1);
        entity->flagsA14 &= ~0x80000000;
    }
    object->position.y = -600.0f - object->position90.z * 40.0f;
    if (entity->value275 <= 250) {
        entity->value275 += 4;
    }
    if (entity->value275 + 4 > 255) {
        entity->value275 = 255;
    }
    if (entity->value276 <= 250) {
        entity->value276 += 4;
    }
    if (entity->value276 + 4 > 255) {
        entity->value276 = 255;
    }
}

/*
 * State handler: in state91 1 it steps through state92. 0: sets value7EC. 1: changes value7EC until the entity is at
 * most 600 above referenceY. 2: calls fn_800FE8C0(entity, 1, 0), as every other state91 does at once.
 */
void fn_80087764(GameEntity *entity) {
    HitDesc hit = {
        -1, { 0.0f, -580.0f, -250.0f }, { 0.0f, 0.0f, 0.0f }, 50.0f, 50.0f, 50.0f, 0x801, 0, 0, 0, 0, 10, { 0, 0, 0 }, 4
    };
    s16 i;

    entity->state830 = 0;
    fn_800A3F44(entity, 1);
    if (entity->state91 == 1) {
        switch (entity->state92) {
        case 0:
            entity->value7EC = 16.0f;
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                entity->value7EC += 5.0f;
            }
            entity->state92++;
            break;
        case 1:
            if (entity->value7EC < 0.0f) {
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    entity->value7EC += 0.05f;
                }
                entity->value7EC -= lbl_80338134 * 1.4f;
                entity->value7EC -= lbl_80338134 * 1.6f;
                for (i = 0; i < 4; i++) {
                    hit.offset.z += 100.0f;
                    fn_800DD9A0(entity, &hit);
                }
            } else {
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    entity->value7EC += 0.05f;
                }
                entity->value7EC += lbl_80338134 * 1.4f;
            }
            if (entity->transform.position.y <= entity->referenceY + 600.0f) {
                entity->state92++;
            }
            break;
        case 2:
            fn_80005378(2, 30, 20.0f);
            fn_80129E1C(entity, 5, 0);
            fn_800FE8C0(entity, 1, 0);
            break;
        }
    } else {
        fn_8019BF80(10);
        fn_800FE8C0(entity, 1, 0);
    }
}
