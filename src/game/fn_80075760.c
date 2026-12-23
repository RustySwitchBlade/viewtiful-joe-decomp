#include "game.h"
#include "game_entity.h"

/* Two shorts of an entity that game_entity.h does not name. */
typedef struct {
    u8 pad0[0x7F4];
    s16 value7F4;
    s16 value7F6;
} EntityShorts;

extern u8 lbl_8021A170[];
extern u8 lbl_8021A1A8[];
void *fn_800DD9A0(GameEntity *, const void *);
void fn_801A8D30(GameEntity *, f32);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Sets an entity's flags and values, calls fn_800DD9A0 on it with two tables, then picks its next state from
   state95. */
void fn_80075760(GameEntity *entity) {
    entity->flags178 |= 0x400000;
    entity->flags8C &= ~0x9700;
    entity->flags8C |= 0x110000;
    entity->value2E8 = 10000.0f;
    fn_800DD9A0(entity, lbl_8021A170);
    fn_800DD9A0(entity, lbl_8021A1A8);
    entity->valueFAC = 400;
    if (entity->state94 == 0x39) {
        entity->countA0 = 1;
        entity->countA2 = 1;
        entity->value9E = 1;
        entity->valueFAC = 1200;
    }
    entity->maxFAE = entity->valueFAC;
    if (entity->countA2 == 0) {
        entity->transform.rotation.y = entity->flags98;
        while (entity->transform.rotation.y >= GAME_PI) {
            entity->transform.rotation.y -= GAME_TAU;
        }
        while (entity->transform.rotation.y <= -GAME_PI) {
            entity->transform.rotation.y += GAME_TAU;
        }
    } else {
        entity->transform.rotation.y = 0.0f;
    }
    fn_801A8D30(entity, 1.4f);
    ((EntityShorts *)entity)->value7F4 = 1;
    ((EntityShorts *)entity)->value7F6 = 0;
    if (entity->state95 == 1) {
        fn_800FE8C0(entity, 2, 0);
    } else if (entity->state95 == 2) {
        entity->flags7A8 |= 0x10;
        entity->flags8C |= 0x10000010;
        entity->alpha277 = 0x60;
        entity->value78 = 0.3f;
        entity->value7C = 0.3f;
        entity->scale80 = 0.3f;
        fn_800FE8C0(entity, 1, 1);
    } else {
        fn_800FE8C0(entity, 1, 0);
    }
}
