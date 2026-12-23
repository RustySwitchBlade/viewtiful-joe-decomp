#include "game.h"
#include "game_entity.h"

extern f32 lbl_8021E47C[16];

void fn_8002DBE0(GameEntity *entity, int a, int b);
f32 fn_80032E28(GameEntity *entity);
void fn_80032FC0(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
void fn_800332C4(const GameVec3 *base, const GameVec3 *direction, GameVec3 *out, f32 scale);
void fn_8003B2D8(void *, s32);
GameWorldObject *fn_8003B5FC(GameVec3 *position, int size, int rangeX, int rangeY, int rangeZ, int type);
int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
void fn_800AED08(GameEntity *entity);
void fn_800B32FC(void *thing, void (*callback)(void *, s32), u16 duration, u32 limit);
int fn_800E36CC(void *object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE8C0(GameEntity *entity, int a, int b);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity *entity, int sound, int b);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);

typedef struct {
    u8 pad0[0xF1];
    s8 difficultyF1;
} GameDifficulty;
#define DIFFICULTY (((GameDifficulty *)lbl_803381B0)->difficultyF1)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* State handler on state92, with valueA4 as the countdown. 0 sets up and falls into 1; 1, 3 and 5
 * turn towards angle2EC and move towards a point 300 above and 100 to one side of lbl_802C6280, at
 * a speed (offset268.x) that grows to 12; 2 and 4 lower position.y by table steps, then raise it
 * again (the table's second half is negative); 6 only turns, then calls fn_800FE8C0 or fn_800FE8D8
 * depending on referenceY. */
void fn_800AE3B4(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    entity->valueA4 -= step;
    switch (entity->state92) {
    case 0:
        fn_800B32FC(entity, fn_8003B2D8, 1000, 0);
        entity->state7E7 = 1;
        entity->value2E8 = 100.0f;
        entity->flags7A8 |= 0x20;
        entity->flags8C |= 0x9000;
        fn_8002DBE0(entity, 0, 0);
        fn_800A42C4(entity, 0x80000000, 0, 0x80000001, 8);
        entity->valueA4 = 60.0f;
        entity->offset268.x = 0.0f;
        entity->state92++;
    case 1:
    case 3:
    case 5:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.20943952f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        {
            GameVec3 v = { 0.0f, 300.0f, 100.0f };

            if (lbl_802C6280.transform.rotation.y > 1.5707964f) {
                v.z = -v.z;
            }
            PSVECAdd(&v, &lbl_802C6280.transform.position, &v);
            entity->offset268.x += step * 0.2f;
            if (entity->offset268.x > 12.0f) {
                entity->offset268.x = 12.0f;
            }
            if (entity->valueA4 < 0.0f) {
                if ((entity->state92 == 1 && (fn_8019D630() & 3) == 0) ||
                    (entity->state92 == 3 && (fn_8019D630() & 1) == 0) || entity->state92 == 5) {
                    entity->valueA4 = fn_8019D6A4() * 10.0f + 20.0f;
                    entity->state92 = 6;
                } else {
                    entity->state92++;
                    entity->valueA4 = 30.0f;
                }
            } else {
                f32 speed = entity->offset268.x;

                if (ABS(fn_80033188(&v, &entity->transform.position)) > speed) {
                    fn_80032FC0(&v, &entity->transform.position, &v);
                    fn_800EA3D0(&v, &v);
                    fn_800332C4(&entity->transform.position, &v, &entity->transform.position,
                                step * entity->offset268.x);
                }
                fn_800E36CC(entity);
                fn_800AED08(entity);
            }
        }
        break;
    case 2:
    case 4: {
        GameVec3 position = entity->vector19C;

        position.y += 40.0f;
        fn_8003B5FC(&position, 4, 0x28, 0x3C, 0x28, 0x34D);
        entity->transform.position.y -= lbl_8021E47C[15 - (((s32)entity->valueA4 >> 1) & 0xF)];
        if (entity->valueA4 < 0.0f) {
            entity->valueA4 = fn_8019D6A4() * 10.0f + 20.0f;
            entity->state92++;
        }
        break;
    }
    case 6:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        fn_800AED08(entity);
        if (entity->valueA4 < 0.0f) {
            if (entity->referenceY < 0.0f) {
                entity->index9C0 = DIFFICULTY == 0 ? 3 : DIFFICULTY == 1 ? 5 : 7;
                fn_800FE8C0(entity, 1, 0x1C);
            } else {
                entity->flags7A8 &= ~0x20;
                fn_800FE8D8(entity, 1, 0x15, 4, 0);
            }
        }
        break;
    }
}

/* State handler on state92, with valueA4 as the countdown. 0 sets up; 1 and 4 turn towards angle2EC
 * and move towards a point 300 above and 100 to one side of lbl_802C6280, at a speed (offset268.x)
 * that grows to 12, until valueA4 runs out; 2 calls fn_800A42C4 and fn_80129E1C, and 3 waits for bit
 * 0x10000 of flags174 before going on to 4. */
void fn_800AE92C(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    entity->valueA4 -= step;
    switch (entity->state92) {
    case 0:
        entity->value2E8 = 100.0f;
        entity->flags7A8 |= 0x20;
        entity->flags8C |= 0x9000;
        fn_8002DBE0(entity, 0, 0);
        fn_800A42C4(entity, 0x80000000, 0, 0x80000001, 3);
        entity->valueA4 = 60.0f;
        entity->state92++;
        break;
    case 1:
    case 4:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.20943952f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        {
            GameVec3 v = { 0.0f, 300.0f, 100.0f };
            f32 speed;

            if (lbl_802C6280.transform.rotation.y > 1.5707964f) {
                v.z = -v.z;
            }
            PSVECAdd(&v, &lbl_802C6280.transform.position, &v);
            entity->offset268.x += step * 0.2f;
            if (entity->offset268.x > 12.0f) {
                entity->offset268.x = 12.0f;
            }
            speed = entity->offset268.x;
            if (ABS(fn_80033188(&v, &entity->transform.position)) > speed) {
                fn_80032FC0(&v, &entity->transform.position, &v);
                fn_800EA3D0(&v, &v);
                fn_800332C4(&entity->transform.position, &v, &entity->transform.position,
                            step * entity->offset268.x);
            }
        }
        fn_800E36CC(entity);
        fn_800AED08(entity);
        if (entity->valueA4 < 0.0f) {
            if (entity->state92 == 1) {
                entity->state92++;
            } else if (entity->state91 == 0x27) {
                fn_800FE8C0(entity, 1, 0x22);
            } else {
                entity->index9C0 = DIFFICULTY == 0 ? 3 : DIFFICULTY == 1 ? 5 : 7;
                fn_800FE8C0(entity, 1, 9);
            }
        }
        break;
    case 2:
        fn_800A42C4(entity, 0x8000000D, 0, 0, 3);
        fn_80129E1C(entity, (fn_8019D630() & 3) + 0x19, 0);
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        fn_800AED08(entity);
        if (entity->flags174 & 0x10000) {
            fn_800A42C4(entity, 0x80000000, 0, 0x80000001, 3);
            entity->valueA4 = fn_8019D6A4() * 60.0f + 60.0f;
            entity->state92++;
        }
        break;
    }
}
