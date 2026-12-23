#include "game.h"
#include "game_entity.h"

/* The part of the entity at 0x5E8, addressed through its own pointer. */
typedef struct {
    u8 pad0[0x100];
    s16 value100;
} EntityPart;

/* Fields that game_entity.h has no name for. */
typedef struct {
    u8 pad0[0x5E8];
    EntityPart part5E8;
    u8 pad6EC[0x81C - 0x6EC];
    int handle81C;
} EntityExtra;
#define EX(e) ((EntityExtra*)(e))

int fn_80129E1C(GameEntity* entity, int sound, int b);
s32 fn_80005378(s32, s32, f32);
void fn_801208B0(int handle);
void fn_80079AE0(GameEntity* entity, f32 value);
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
s32 fn_8019D630(void);
extern const u8 lbl_8021A528[];

/* Runs the step state91 selects: step 1 moves the entity along z while turning it, until z passes 20540;
   part5E8.value100 only slows it (unless flagsA70 has 0x8000000) and ends handle81C. Step 3 calls fn_800F47C8
   once, step 4 sets index9C to 30. Then counts index9C and value9E down to 0. */
void fn_80079558(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    EntityPart* part = &EX(entity)->part5E8;

    switch (entity->state91) {
        case 0:
            entity->state91++;
            break;
        case 1:
            entity->valueA4 += step;
            if (entity->valueA4 > 45.0f) {
                EX(entity)->handle81C = fn_80129E1C(entity, 2, 0);
                entity->valueA4 = 0.0f;
            }
            entity->transform.position.z += entity->offset268.z * step;
            entity->transform.rotation.x += entity->offset268.z * step * 0.5f * GAME_PI / 180.0f;
            if (entity->offset268.z < 8.0f) {
                entity->offset268.z += 0.05f;
            }
            if (part->value100 != 0) {
                fn_80005378(2, 5, 10.0f);
                if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
                    entity->offset268.z *= 0.2f;
                }
                fn_801208B0(EX(entity)->handle81C);
                EX(entity)->handle81C = 0;
            }
            if (entity->transform.position.z > 20540.0f) {
                entity->transform.position.z = 20540.0f;
                entity->state91 = 3;
            }
            break;
        case 2:
            break;
        case 3:
            if (EX(entity)->handle81C != 0) {
                fn_801208B0(EX(entity)->handle81C);
                EX(entity)->handle81C = 0;
            }
            fn_80129E1C(entity, 1, 0);
            fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, GAME_PI, 0.0f, -2200.0f, 20710.0f, 0, 0);
            if (entity->state95 != 1) {
                fn_80005378(2, 30, 20.0f);
            }
            entity->state91++;
            break;
        case 4:
            entity->index9C = 30;
            entity->transform.position.z = 20540.0f;
            break;
    }
    entity->index9C--;
    entity->value9E--;
    if (entity->index9C <= 0) {
        entity->index9C = 0;
    }
    if (entity->value9E <= 0) {
        entity->value9E = 0;
    }
}

/* Runs the step state91 selects (0-4 and 10); valueA4 is the timer or turned angle that steps 2, 3 and 4 wait on. */
void fn_800797E8(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    f32 move;
    s8 angle;

    switch (entity->state91) {
        case 0:
            entity->flags7A8 &= ~1;
            entity->flags8C &= ~0xB000;
            entity->valueA4 = 0.0f;
            entity->state91++;
            break;
        case 1:
            if (entity->flagsA14 & 0x40000000) {
                entity->valueA4 = 0.0f;
                entity->state91++;
            }
            break;
        case 2:
            entity->valueA4 += step;
            if (entity->valueA4 > 120.0f) {
                fn_80129E1C(entity, 2, 0);
                entity->valueA4 = 0.0f;
                entity->valueA8 = 10.0f;
                entity->state91++;
            }
            break;
        case 3:
            move = -step; /* its own statement: x += -step compiles to a subtraction */
            entity->transform.position.x += move;
            if (entity->transform.position.x <= 130.0f) {
                entity->transform.position.x = 130.0f;
            }
            entity->transform.rotation.x += step * 0.08726647f;
            entity->valueA4 += step * 0.08726647f;
            entity->valueA8 += step;
            if (entity->valueA8 >= 10.0f) {
                entity->valueA8 = 0.0f;
                fn_80079AE0(entity, 1.0f);
            }
            if (entity->valueA4 >= GAME_PI) {
                if (entity->transform.position.x <= 130.0f) {
                    fn_80129E1C(entity, 3, 0);
                    if (entity->state95 != 1) {
                        fn_80005378(2, 60, 15.0f);
                    }
                    entity->state91 = 10;
                } else {
                    if (entity->state95 != 1) {
                        fn_80005378(2, 5, 10.0f);
                    }
                    entity->valueA4 = 0.0f;
                    entity->state91++;
                }
            }
            break;
        case 4:
            angle = fn_8019D630();
            angle %= 2;
            entity->transform.rotation.z = angle * GAME_PI / 180.0f;
            entity->valueA4 += step;
            if (entity->valueA4 >= 20.0f) {
                entity->state91 = 2;
            }
            break;
        case 10:
            fn_800DD9A0(entity, lbl_8021A528);
            break;
    }
}
