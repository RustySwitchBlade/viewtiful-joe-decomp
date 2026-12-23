#include "game.h"
#include "game_entity.h"

/* The object fn_800EF7A8 updates; only the fields used here. */
typedef struct MovingObject {
    GameTransform transform;
    u8 pad78[0x95 - 0x78];
    u8 mode95;
    u8 pad96[0xA4 - 0x96];
    f32 angleStepA4;
    f32 radiusA8;
    f32 angleAC;
    u8 padB0[0x304 - 0xB0];
    s32 id304;
    u8 pad308[0x7B0 - 0x308];
    f32 baseY7B0;
    u8 pad7B4[0x808 - 0x7B4];
    struct MovingObject *part808;
} MovingObject;

f64 fn_801B527C(f64 angle);
f64 fn_801B5398(f64 angle);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *sum);

/* Moves the entity, passing the same offset to fn_800E9730 for its id304 and that of part808. With mode95 0 it goes down
 * (to 200 below baseY7B0) when either id is the player's id30C and a further test holds (flags174 for the entity, height
 * above referenceY for the part), up (to 200 above) when either is id314 and the player
 * is within 45 of limit2E0, and back towards baseY7B0 otherwise. Else bits 0 and 1 of mode95 set the z and y offsets
 * from the angle, which advances by angleStepA4. */
void fn_800EF7A8(MovingObject *entity)
{
    GameEntity *player = &lbl_802C6280;
    MovingObject *part = entity->part808;
    GameVec3 delta = {0.0f, 0.0f, 0.0f};
    int contact = 0;
    f32 step = lbl_803381B0->value52484;

    if (entity->mode95 == 0) {
        if (part != NULL) {
            if (part->id304 == player->id30C && player->transform.position.y - player->referenceY < 1.0f) {
                contact = 1;
            }
            if (part->id304 == player->id314 && player->transform.position.y >= player->limit2E0 - 45.0f) {
                contact = 2;
            }
        }
        if ((entity->id304 == player->id30C && (player->flags174 & 0x100000)) || contact == 1) {
            if (player->kind90 == 1 && player->state91 == 0x0E) {
                delta.y -= step * 4.0f;
            } else {
                delta.y -= step;
            }
            fn_800E9730(entity->id304, &delta, 1, 0);
            if (part != NULL) {
                fn_800E9730(part->id304, &delta, 1, 0);
            }
            PSVECAdd(&entity->transform.position, &delta, &entity->transform.position);
            if (entity->transform.position.y < entity->baseY7B0 - 200.0f) {
                entity->transform.position.y = entity->baseY7B0 - 200.0f;
            }
        } else if ((entity->id304 == player->id314 && player->transform.position.y >= player->limit2E0 - 45.0f) ||
                   contact == 2) {
            if (player->kind90 == 1 && player->state91 == 0x0D) {
                delta.y += step * 4.0f;
            } else {
                delta.y += step;
            }
            fn_800E9730(entity->id304, &delta, 1, 0);
            if (part != NULL) {
                fn_800E9730(part->id304, &delta, 1, 0);
            }
            PSVECAdd(&entity->transform.position, &delta, &entity->transform.position);
            if (entity->transform.position.y > entity->baseY7B0 + 200.0f) {
                entity->transform.position.y = entity->baseY7B0 + 200.0f;
            }
        } else {
            if (entity->transform.position.y < entity->baseY7B0) {
                delta.y += step;
            }
            if (entity->transform.position.y > entity->baseY7B0) {
                delta.y -= step;
            }
            fn_800E9730(entity->id304, &delta, 1, 0);
            if (part != NULL) {
                fn_800E9730(part->id304, &delta, 1, 0);
            }
            PSVECAdd(&entity->transform.position, &delta, &entity->transform.position);
        }
    } else {
        if (entity->mode95 & 1) {
            delta.z = fn_801B527C(entity->angleAC * GAME_PI / 180.0f) * entity->radiusA8 * step;
        }
        if (entity->mode95 & 2) {
            delta.y = fn_801B5398(entity->angleAC * GAME_PI / 180.0f) * entity->radiusA8 * step;
        }
        entity->angleAC += entity->angleStepA4 * step;
        if (entity->angleAC >= 360.0f) {
            entity->angleAC -= 360.0f;
        }
        fn_800E9730(entity->id304, &delta, 1, 0);
        if (part != NULL) {
            fn_800E9730(part->id304, &delta, 1, 0);
        }
        PSVECAdd(&entity->transform.position, &delta, &entity->transform.position);
    }
}
