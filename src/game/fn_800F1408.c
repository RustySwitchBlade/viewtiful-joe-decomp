#include "game.h"
#include "game_entity.h"

#define ANGLE(x) ((f32)(x) * 360.0f * (1.0f / 4096.0f))

typedef struct WorldObject {
    u8 pad0[0x40];
    GameVec3 offset;
    u8 pad4C[0x5C - 0x4C];
    f32 value5C;
    f32 value60;
    u8 pad64[0x70 - 0x64];
    f32 value70;
    u8 pad74[0x7C - 0x74];
    f32 angle7C;
    u8 pad80[0x88 - 0x80];
    f32 angle88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    u8 pad9C[0xC4 - 0x9C];
    f32 valueC4;
} WorldObject;

typedef struct HitBox {
    u8 pad0[0x38];
} HitBox;

typedef struct HitRecord {
    u8 pad0[0x3F];
    u8 value3F;
} HitRecord;

extern HitBox lbl_802257EC[];
extern HitBox lbl_802258CC[];

HitRecord *fn_800DD9A0(GameEntity *entity, const HitBox *box);
void fn_800FE8C0(GameEntity *entity, int a, int b);
WorldObject *fn_800C503C(int type, int a, u32 b, int c);
GameEntity *fn_8019D610(u32 id, int a);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_8019C7CC(GameEntity *entity);
u32 fn_8019D630(void);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

/*
 * If state95 is 1, raises alpha277 by 10 per call up to 128, adds value52484 to valueA4 and calls fn_800FE8C0 once
 * that reaches 12. Otherwise calls fn_8019C7CC or fn_800FE8C0 if the owner's flag7D0 is clear. If it is set, the
 * owner's kind90 is 1, its state91 is 3 or 5 and its value796 is 0, moves value796 to the owner and runs that state's
 * boxes while the owner's frame is in range, doubling value3F of what they return if modeC8C is 5.
 * The owner is read before it is compared with NULL, as in the original.
 */
void fn_800F1408(GameEntity *entity)
{
    GameEntity *owner = (GameEntity *)entity->unk250;
    f32 frame = (u32)owner->valueF4;
    f32 dt = lbl_803381B0->value52484;
    HitRecord *hit;
    u32 i;

    if (entity->state95 == 1) {
        if (entity->alpha277 < 128.0f) {
            entity->alpha277 += 10.0f;
        }
        if (entity->alpha277 > 128.0f) {
            entity->alpha277 = 128;
        }
        entity->valueA4 += dt;
        if (entity->valueA4 >= 12.0f) {
            fn_800FE8C0(entity, 2, 0);
        }
    } else if (owner->flag7D0 == 0 || owner == NULL) {
        if (owner->state91 == 8) {
            fn_8019C7CC(entity);
        } else {
            fn_800FE8C0(entity, 2, 0);
        }
    } else if (owner->kind90 == 1 && owner->value796 == 0) {
        if (owner->state91 == 3) {
            owner->value796 = entity->value796;
            entity->value796 = 0;
            if (frame >= 40.0f && frame <= 52.0f) {
                for (i = 0; i < 4; i++) {
                    hit = fn_800DD9A0(entity, &lbl_802257EC[i]);
                    if (lbl_803381B0->modeC8C == 5 && hit != NULL) {
                        hit->value3F <<= 1;
                    }
                }
            }
        } else if (owner->state91 == 5) {
            owner->value796 = entity->value796;
            entity->value796 = 0;
            if (frame >= 46.0f && frame <= 55.0f) {
                for (i = 0; i < 6; i++) {
                    hit = fn_800DD9A0(entity, &lbl_802258CC[i]);
                    if (lbl_803381B0->modeC8C == 5 && hit != NULL) {
                        hit->value3F <<= 1;
                    }
                }
            }
        }
    }
}

/*
 * If state95 is 1, lowers alpha277 by 8 per call and calls fn_8019C7CC once it is below 8. Otherwise creates the
 * objects 0x249-0x24D, if there is an owner, and calls fn_8019C7CC. Each object gets a set offset, turned by the
 * rotation of what fn_8019D610 returns for the owner.
 * i is unsigned, so the -i of cases 3 and 4 stores 377487360.0 in angle88, as the original does.
 */
void fn_800F16B8(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *owner = (GameEntity *)entity->unk250;
    GameMatrix matrix;
    GameVec3 offset;
    WorldObject *object;
    GameEntity *node;
    u32 i;

    if (entity->state95 == 1) {
        entity->alpha277 -= 8;
        if (entity->alpha277 < 8) {
            fn_8019C7CC(entity);
        }
    } else {
        lbl_803381B0->value5246E = 1000;
        fn_80129E1C(entity, 0, 0);
        if (owner != NULL) {
            for (i = 0; i < 5; i++) {
                object = fn_800C503C(i + 0x249, 2, owner->value84, 6);
                if (object != NULL) {
                    switch (i) {
                    case 0:
                        node = fn_8019D610(owner->value84, 6);
                        offset.x = -50.0f;
                        offset.y = 0.0f;
                        offset.z = 180.0f;
                        fn_800F89C4(matrix, node->transform.rotation);
                        PSMTXMultVec(matrix, &offset, &offset);
                        PSVECAdd(&object->offset, &offset, &object->offset);
                        object->value5C = 12.0f;
                        object->angle7C = ANGLE(100);
                        object->angle88 = ANGLE(i + 2);
                        break;
                    case 1:
                        node = fn_8019D610(owner->value84, 6);
                        offset.x = -50.0f;
                        offset.y = 0.0f;
                        offset.z = 50.0f;
                        fn_800F89C4(matrix, node->transform.rotation);
                        PSMTXMultVec(matrix, &offset, &offset);
                        PSVECAdd(&object->offset, &offset, &object->offset);
                        object->value5C = 6.0f;
                        object->angle7C = ANGLE(90);
                        object->angle88 = ANGLE(i + 2);
                        break;
                    case 2:
                        node = fn_8019D610(owner->value84, 6);
                        offset.x = -50.0f;
                        offset.y = 0.0f;
                        offset.z = 180.0f;
                        fn_800F89C4(matrix, node->transform.rotation);
                        PSMTXMultVec(matrix, &offset, &offset);
                        PSVECAdd(&object->offset, &offset, &object->offset);
                        object->value5C = 10.0f;
                        object->angle7C = ANGLE(90);
                        object->angle88 = ANGLE(i + 2);
                        break;
                    case 3:
                        node = fn_8019D610(owner->value84, 6);
                        offset.x = -10.0f;
                        offset.y = 0.0f;
                        offset.z = -100.0f;
                        fn_800F89C4(matrix, node->transform.rotation);
                        PSMTXMultVec(matrix, &offset, &offset);
                        PSVECAdd(&object->offset, &offset, &object->offset);
                        object->value5C = 2.0f;
                        object->angle7C = ANGLE(90);
                        object->angle88 = ANGLE(-i);
                        break;
                    case 4:
                        node = fn_8019D610(owner->value84, 6);
                        offset.x = -10.0f;
                        offset.y = 0.0f;
                        offset.z = -80.0f;
                        object->value5C = 8.0f;
                        fn_800F89C4(matrix, node->transform.rotation);
                        PSMTXMultVec(matrix, &offset, &offset);
                        PSVECAdd(&object->offset, &offset, &object->offset);
                        object->angle7C = ANGLE(90);
                        object->angle88 = ANGLE(-i);
                        break;
                    }
                    object->valueC4 = 0.97f;
                    object->value70 = -1.3f;
                    object->value98 = 1.6f;
                    if (player->transform.position.z >= entity->transform.position.z) {
                        object->value60 = -3.0f - (f32)(i * (fn_8019D630() & 3));
                    } else {
                        object->value60 = (f32)(i * (fn_8019D630() & 3)) + 3.0f;
                    }
                    object->value60 *= 1.5f;
                }
            }
        }
        fn_8019C7CC(entity);
    }
}
