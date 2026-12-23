/* Sets up one stage: spawns six fn_8009F4E8 entities and at most one fn_8009F3C4 entity, has fn_8012A0E4 open
   stream 0 in slot 0 if it is free, and clears a flag on the object fn_8011C894 finds for 0x204. */
#include "game.h"

/* The words of Game this file touches, by offset. */
typedef struct {
    u8 pad0[0xF4];
    s32 flagsF4;
    u8 padF8[0x100 - 0xF8];
    s32 flags100;
    u8 pad104[0x144 - 0x104];
    s32 flags144;
    u8 pad148[0x160 - 0x148];
    s8 value160;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

/* What fn_8011C894 returns, up to the one field used here. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
} Switch;

s32 fn_8018B66C(s32);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
Switch *fn_8011C894(s32);

void fn_80114B88(void)
{
    GameEntity *entity;
    Switch *sw;

    if (fn_8018B66C(GW->value160) == 0) {
        GW->flagsF4 &= ~5;
    }

    entity = fn_8009F4E8(1, 0x6B707, 0x43, 3, 1, 0.0f, 48.0f, 0.0f, 10154.0f, 0x1004202, 0xFF, 0);
    if (entity != NULL) {
        entity->valueA8 = 93.96508f;
        entity->flagsA14 |= 0x80000000;
        if (GW->flags144 & 0x10000000) {
            entity->state95 = 3;
        }
    }
    entity = fn_8009F4E8(2, 0x6B707, 0x43, 0, 1, 0.0f, 47.0f, 0.0f, 12030.0f, 0x1000202, 0xFF, 0);
    if (entity != NULL) {
        entity->valueA8 = 93.96508f;
        entity->flagsA14 |= 0x80000000;
        if (GW->flags144 & 0x8000000) {
            entity->state95 = 3;
        }
    }
    entity = fn_8009F4E8(3, 0x6B747, 0x43, 4, 3, 0.0f, 49.0f, -95.0f, 14033.0f, 0x1004202, 0xFF, 0);
    if (entity != NULL) {
        entity->valueA8 = 92.81916f;
        entity->flagsA14 |= 0x80000000;
        if (GW->flags144 & 0x8000000) {
            entity->state95 = 3;
        }
    }
    entity = fn_8009F4E8(4, 0x6B747, 0x43, 0, 2, 0.0f, 76.0f, 850.0f, 18625.0f, 0x1000202, 0xFF, 0);
    if (entity != NULL) {
        entity->valueA8 = 93.96508f;
        entity->flagsA14 |= 0x80000000;
        if (GW->flags144 & 0x2000000) {
            entity->state95 = 3;
        }
    }
    entity = fn_8009F4E8(5, 0x6B747, 0x43, 3, 7, 0.64f, 61.0f, 863.0f, 21614.0f, 0x1004202, 0xFF, 0);
    if (entity != NULL) {
        entity->valueA8 = 114.59155f;
        entity->flagsA14 |= 0x80000000;
        if (GW->flags144 & 0x2000000) {
            entity->state95 = 3;
        }
    }
    fn_8009F4E8(-1, 0x6B707, 0x8F, 1, 1, 0.0f, 5.0f, -90.0f, 13178.0f, 0x1000202, 0xFF, 0);

    if (fn_8018B66C(GW->value160) == 0 && !(GW->flags100 & 0x10000000)) {
        entity = fn_8009F3C4(-1, 0x6B707, 0, 0, 0xFF, 3.1415927f, 0.0f, 0.0f, 3100.0f, 0x100301, 0xFF, 0);
        if (entity != NULL) {
            entity->flags7A8 |= 0x10;
        }
    }
    fn_8012A0E4(0, 0);
    sw = fn_8011C894(0x204);
    if (sw != NULL) {
        sw->flags8C &= ~4;
    }
}
