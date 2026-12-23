#include "game.h"
#include "game_entity.h"

int fn_80129E1C(GameEntity* entity, int sound, int b);
f32 fn_8019D704(void);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
int fn_800A1C24(GameEntity* entity, int type);
GameEntity* fn_800A1DAC(int a, int type);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* z offsets of the created entities, the same for both rows */
static const f32 lbl_80202938[5] = { -91.0f, -41.0f, 9.0f, 58.999996f, 109.0f };

/* Placeholder: four orders of the numbers 0-9 that lie between the offsets above and the constants of fn_800F3038,
 * which doesn't read them. */
const u8 lbl_8020294C[4][10] __attribute__((section(".rodata"))) = {
    { 6, 1, 3, 9, 4, 7, 5, 2, 8, 0 },
    { 3, 7, 1, 8, 2, 4, 9, 6, 0, 5 },
    { 6, 1, 3, 9, 4, 7, 5, 2, 8, 0 },
    { 3, 7, 1, 8, 2, 4, 9, 6, 0, 5 },
};

/* Turns rotation.z down past -0.65, then creates 0x96B007 entities, one or two each time valueA4 has counted to 180,
 * until index9C has reached 5 (10 when byte 0xF1 of the game is above 1); from the sixth on they go in a second row.
 * Then turns rotation.z back to 0 and calls fn_800FE8C0 once no active entity has a state94 of 0x54, or earlier when
 * bit 0x20000000 of flagsAAC is set. */
void fn_800F3038(GameEntity* entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity* child;
    u32 count;
    u32 i;
    f32 y;
    f32 z;

    switch (entity->state92) {
    case 0:
        lbl_803381B0->flagsAAC &= ~0x20000000;
        entity->transform.rotation.z = 0.0f;
        entity->index9C = 0;
        fn_80129E1C(entity, 0, 0);
        entity->state92++;
    case 1:
        entity->transform.rotation.z -= 0.02f;
        while (entity->transform.rotation.x >= 3.1415927f) {
            entity->transform.rotation.x -= 6.2831855f;
        }
        while (entity->transform.rotation.x <= -3.1415927f) {
            entity->transform.rotation.x += 6.2831855f;
        }
        if (entity->transform.rotation.z < -0.65f) {
            lbl_803381B0->value1BC8 = 500.0f;
            lbl_803381B0->value1BBC = -0.3f;
            entity->state92++;
        }
        break;
    case 2:
        if ((s8)lbl_803381B0->resetArea[0x11] > 1 || lbl_803381B0->modeC8C == 5) {
            count = 2;
        } else {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            u8 n = entity->index9C;

            if (n < 5) {
                y = entity->transform.position.y + 52.0f;
                z = entity->transform.position.z + lbl_80202938[n];
            } else {
                y = entity->transform.position.y + 1.0f;
                z = entity->transform.position.z + lbl_80202938[n - 5];
            }
            child = fn_8009F3C4(-1, 0x96B007, 0x54, 0, 0xFF, fn_8019D704() / 10.0f + -1.5707964f,
                                entity->transform.position.x - 125.0f, y, z, 0x202, 0, entity->group794);
            if (child != NULL) {
                child->value78 = 0.3f;
                child->value7C = 0.3f;
                child->scale80 = 0.3f;
                child->transform.rotation.x = -0.2f;
                fn_800FE8D8(child, 1, 1, 2, 0);
                child->flags7A8 &= ~1;
                child->angle7B0 = 3.0f;
                child->value7B4 = 0.03f;
                child->value7C4 = 5.0f;
            }
            entity->index9C++;
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 3:
        entity->valueA4 += dt;
        if (entity->valueA4 >= 180.0f) {
            int limit = 5;

            if ((s8)lbl_803381B0->resetArea[0x11] > 1) {
                limit = 10;
            }
            if (entity->index9C >= limit) {
                fn_80129E1C(entity, 1, 0);
                entity->state92++;
            } else {
                entity->state92 = 2;
            }
        }
        break;
    case 4:
        entity->valueA4 += dt;
        if (entity->valueA4 >= 90.0f) {
            entity->state92++;
        }
        break;
    case 5:
        entity->transform.rotation.z += 0.06f;
        while (entity->transform.rotation.x >= 3.1415927f) {
            entity->transform.rotation.x -= 6.2831855f;
        }
        while (entity->transform.rotation.x <= -3.1415927f) {
            entity->transform.rotation.x += 6.2831855f;
        }
        if (entity->transform.rotation.z >= 0.0f) {
            entity->transform.rotation.z = 0.0f;
            entity->state92++;
        }
        break;
    case 6:
        if (fn_800A1C24(NULL, 0x54) == 0) {
            if (fn_800A1DAC(0, 0x7D) == NULL) {
                lbl_803381B0->value1BC8 = 0.0f;
                lbl_803381B0->value1BBC = 0.0f;
            }
            fn_800FE8C0(entity, 1, 0);
        } else if (lbl_803381B0->flagsAAC & 0x20000000) {
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}
