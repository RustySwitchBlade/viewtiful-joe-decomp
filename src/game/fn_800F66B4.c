#include "game.h"

/* The parts of the two entities these functions use. */
typedef struct Other6704 {
    u8 pad0[0xA14];
    u32 flagsA14;
} Other6704;

typedef struct Entity6704 {
    u8 pad0[0x74];
    f32 angle74;
    u8 pad78[0x90 - 0x78];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0xA0 - 0x93];
    s16 valueA0;
    s16 indexA2;
    u8 padA4[0xAC - 0xA4];
    f32 valueAC;
    f32 valueB0;
    u8 padB4[0x250 - 0xB4];
    Other6704 *other250;
    u8 pad254[0x2B4 - 0x254];
    s8 table2B4[6];
} Entity6704;

f32 fn_800F6964(f32 angle);
void fn_800F6A1C(Entity6704 *entity);
u8 fn_800F6B10(Entity6704 *entity);
extern f32 lbl_803381FC;

f32 fn_800EA358(f32);
f32 fn_800E94BC(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(Other6704 *entity, int sound, int b);
void fn_800FE8C0(Entity6704 *entity, s32, s32);
void fn_800F6B54(Entity6704 *entity, s32);

void fn_800F66B4(Entity6704 *entity)
{
    entity->valueA0 = -1;
    fn_800F6B54(entity, 0);
    entity->valueAC = 1.0f;
    entity->kind90++;
}

/* Turns angle74 towards a target in steps, or by fn_800F6A1C, as state91 and state92 say, then stores the index
   fn_800F6B10 gives for the angle. */
void fn_800F6704(Entity6704 *entity)
{
    Other6704 *other = entity->other250;
    f32 angle;
    s16 i;

    switch (entity->state91) {
    case 0:
        break;
    case 1:
        fn_800F6A1C(entity);
        break;
    case 2:
    case 3:
    case 4:
        switch (entity->state92) {
        case 0:
            if (entity->state91 == 2) {
                angle = fn_800F6964(entity->angle74) + 0.2617994f;
            } else {
                for (i = 0; i < 6; i++) {
                    if (entity->table2B4[i] == entity->valueA0) {
                        break;
                    }
                }
                angle = i * 1.0471976f + 0.2617994f;
                if (entity->state91 == 4) {
                    entity->angle74 = angle;
                } else {
                    if (angle < entity->angle74) {
                        angle += 6.2831855f;
                    }
                    if (fn_800F6B10(entity) != i) {
                        fn_800F6A1C(entity);
                        break;
                    }
                }
            }
            if (entity->state91 != 4) {
                entity->angle74 += fn_800E94BC(entity->angle74, angle, 0.17453294f);
            }
            if (fabs(entity->angle74 - angle) <= 1.1920928955078125e-07 || entity->state91 == 4) {
                if (other != NULL) {
                    fn_80129E1C(other, 0, 0);
                }
                entity->angle74 = angle;
                entity->state92++;
            }
            break;
        case 1:
            entity->valueB0 = 0.0f;
            angle = fn_800F6964(entity->angle74);
            entity->angle74 += fn_800E94BC(entity->angle74, angle, 0.17453294f);
            if (fabs(entity->angle74 - angle) <= 1.1920928955078125e-07) {
                entity->angle74 = angle;
                fn_800FE8C0(entity, 1, 5);
            }
            break;
        }
        break;
    case 5:
        break;
    }
    entity->indexA2 = fn_800F6B10(entity);
}

void fn_800F694C(Entity6704 *entity)
{
    entity->kind90 = 1;
}

void fn_800F6958(Entity6704 *entity)
{
    entity->kind90 = 1;
}

/* Rounds an angle to a multiple of 60 degrees. */
f32 fn_800F6964(f32 angle)
{
    u32 sixth = (angle + 0.5235988f) * 6.0f / 6.2831855f;

    angle = sixth * 1.0471976f;
    if (fabs(angle) <= 1.1920928955078125e-07) {
        angle = 0.0f;
    }
    return angle;
}

/* Adds to valueB0, up to a limit, and turns angle74 by it (valueB0 is in degrees). */
void fn_800F6A1C(Entity6704 *entity)
{
    Game *game = lbl_803381B0;
    Other6704 *other = entity->other250;
    f32 scale = lbl_803381FC;
    f32 v;
    f32 max;

    if (game->flagsAA4 & 0x40000000) {
        scale /= 5.0f;
    }
    entity->valueAC = 1.0f;
    if ((other->flagsA14 & 0x200000) && !(game->flagsA70 & 0x8000000)) {
        if (game->flagsAA4 & 0x8000000) {
            entity->valueAC = 0.8f;
        } else {
            entity->valueAC = 0.01f;
        }
    }
    v = entity->valueAC;
    max = v * 19.0f;
    if ((entity->valueB0 = (v + v) * scale + entity->valueB0) > max) {
        entity->valueB0 = max;
    }
    entity->angle74 = fn_800EA358(entity->angle74 = entity->valueB0 * 3.1415927f / 180.0f * scale + entity->angle74);
}
