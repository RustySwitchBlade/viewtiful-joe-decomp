#include "game.h"
#include "game_entity.h"

/* fn_800B2854 sets the same fields: two points, a third it compares with the second, and 12 at 0x24. */
typedef struct PointSet {
    GameVec3 point0;
    GameVec3 pointC;
    GameVec3 point18;
    s32 value24;
    u8 pad28[0x44 - 0x28];
} PointSet;

/* The entity as this function sees it: two point sets from 0xA24, where GameEntity has flags. */
typedef struct Mover {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 index9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0x19C - 0xA8];
    GameVec3 vector19C;
    u8 pad1A8[0x214 - 0x1A8];
    f32 angle214;
    u8 pad218[0x25C - 0x218];
    GameVec3 position25C;
    u8 pad268[0x277 - 0x268];
    u8 alpha277;
    u8 pad278[0x2D4 - 0x278];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    GameWorldObject* object774;
    u8 pad778[0x7A8 - 0x778];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u8 pad7E8[0xA24 - 0x7E8];
    PointSet pointsA24[2];
} Mover;

/* Offsets from the player's position, picked by index9C. */
extern GameVec3 lbl_8021567C[4];

f32 fn_80032E28(Mover* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(Mover* entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
u32 fn_8019D630(void);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3* in, GameVec3* out);
void PSVECAdd(GameVec3* a, GameVec3* b, GameVec3* ab);
void fn_800FE8C0(Mover* entity, int a, int b);

#define PLAYER ((Mover*)&lbl_802C6280)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Turns the entity towards the angle fn_80032E28 returns, then runs its five states: 0 sets flags, 1 lowers alpha277
   to 0, 2 picks one of two offsets from the player at random, stores points built from both and moves the entity to
   the picked one, 3 places it again, on the other side in z if the stored points or the height call for it, 4 raises
   alpha277 to 0xFF and picks the next state. */
void fn_80029F08(Mover* entity) {
    Mover* player = PLAYER;
    f32 frame = lbl_803381B0->value52484;

    entity->angle2EC = fn_80032E28(entity);
    entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    entity->valueA4 += frame;
    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 5, 0, 1, 6);
        entity->valueA4 = 0.0f;
        entity->flags8C = (entity->flags8C | 0x14) & ~0x9700;
        entity->object774->flagsD0 |= 0x1000;
        entity->state7E7 = 1;
        entity->flags7A8 |= 0x30;
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        if (entity->alpha277 < 7) {
            entity->alpha277 = 0;
        } else {
            entity->alpha277 -= 7;
        }
        if (entity->valueA4 > 20.0f) {
            entity->alpha277 = 0;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (entity->valueA4 > 10.0f) {
            GameVec3 base;
            GameVec3 a;
            GameVec3 b;
            GameMatrix m;
            f32 angle;
            int index;

            index = fn_8019D630() & 1;
            entity->index9C = index;
            angle = player->angle214;
            /* Not through the local: the original loads the player's address again here. */
            if (PLAYER->transform.position.y < 0.0f) {
                fn_800FE8C0(entity, 1, 1);
                break;
            }
            base = PLAYER->vector19C;
            base.y += 10.0f;
            a = lbl_8021567C[index];
            b = lbl_8021567C[index ^ 1];
            PSMTXRotRad(m, 'y', angle);
            PSMTXMultVec(m, &a, &a);
            PSVECAdd(&base, &a, &a);
            PSMTXRotRad(m, 'y', angle);
            PSMTXMultVec(m, &b, &b);
            PSVECAdd(&base, &b, &b);
            entity->flags8C |= 0x01000000;
            entity->pointsA24[0].value24 = 12;
            entity->pointsA24[0].point0 = base;
            entity->pointsA24[0].pointC = a;
            entity->pointsA24[1].value24 = 12;
            entity->pointsA24[1].point0 = base;
            entity->pointsA24[1].pointC = b;
            entity->flags7A8 |= 1;
            entity->transform.position = player->transform.position;
            entity->transform.position.y += lbl_8021567C[entity->index9C].y;
            entity->transform.position.z += lbl_8021567C[entity->index9C].z;
            entity->state92++;
        }
        break;
    case 3: {
        int mirrored = 0;

        if (entity->pointsA24[0].point18.x != entity->pointsA24[0].pointC.x
            || entity->pointsA24[0].point18.y != entity->pointsA24[0].pointC.y
            || entity->pointsA24[0].point18.z != entity->pointsA24[0].pointC.z) {
            mirrored = 1;
        } else if (entity->pointsA24[1].point18.x != entity->pointsA24[1].pointC.x
                   || entity->pointsA24[1].point18.y != entity->pointsA24[1].pointC.y
                   || entity->pointsA24[1].point18.z != entity->pointsA24[1].pointC.z) {
            mirrored = 0;
        } else if (entity->referenceY < 0.0f || ABS(entity->transform.position.y - entity->referenceY) > 50.0f) {
            mirrored = 1;
        }
        if (!mirrored) {
            entity->transform.position = player->transform.position;
            entity->transform.position.y += lbl_8021567C[entity->index9C].y;
            entity->transform.position.z += lbl_8021567C[entity->index9C].z;
        } else {
            entity->transform.position = player->transform.position;
            entity->transform.position.y += lbl_8021567C[entity->index9C].y;
            entity->transform.position.z -= lbl_8021567C[entity->index9C].z;
        }
        entity->position25C = entity->transform.position;
        entity->alpha277 = 0;
        entity->state92++;
        break;
    }
    case 4:
        if (entity->alpha277 > 0xF8) {
            entity->alpha277 = 0xFF;
            entity->flags7A8 &= ~0x10;
            entity->flags8C |= 0x9700;
            entity->flags8C &= ~0x10;
            entity->object774->flagsD0 &= ~0x1000;
            entity->state7E7 = 0;
            entity->flags7A8 &= ~0x20;
            if (entity->transform.position.y > entity->referenceY + 50.0f || entity->referenceY < 0.0f) {
                fn_800FE8C0(entity, 1, 1);
            } else {
                fn_8019D630();
                fn_800FE8C0(entity, 1, 0xE);
            }
        } else {
            entity->alpha277 += 7;
        }
        break;
    }
}
