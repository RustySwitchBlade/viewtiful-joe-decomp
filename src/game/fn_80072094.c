#include "game.h"

#define GAME lbl_803381B0
#define BOOSTED (GAME->flagsAA4 & 0x40000000)

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x78];
    GameVec3 scale;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 pad90[5];
    u8 state95;
    u8 pad96[0x250 - 0x96];
    u32 link250;
    u8 pad254[0x277 - 0x254];
    u8 alpha277;
    u8 pad278[0x2E8 - 0x278];
    f32 value2E8;
    u8 pad2EC[0x5E4 - 0x2EC];
    u32 flags5E4;
    u8 pad5E8[0x796 - 0x5E8];
    u8 value796;
    u8 pad797[0x7AC - 0x797];
    GameVec3 velocity7AC;
    u8 pad7B8[0x7F4 - 0x7B8];
    s16 value7F4;
    s16 value7F6;
    u8 pad7F8[0xFAC - 0x7F8];
    s16 valueFAC;
} Actor;

extern u8 lbl_80219800[];

void *fn_800DD9A0(Actor *, const void *);
int fn_800E348C(Actor *, int, int, int, int);
void fn_800FE8C0(Actor *, int, int);
Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800EA618(void *, Actor *, int);

/* Sets an entity's flags and z speed (80 when state95 is 1, otherwise 180). When flagsAA4 of Game has 0x40000000 and
   value52453 is set, it sets alpha277 to 255 and the speed to 2; otherwise it lowers alpha277 by 0x19 and
   raises the speed by 6.4, up to 180. Then it spawns an object linked to the entity and doubles its scale. */
void fn_80072094(Actor *e) {
    Actor *effect;

    e->flags8C &= ~0x700;
    e->flags8C &= ~0x8000;
    e->flags8C |= 0x901010;
    e->flags5E4 |= 0x80;
    e->value2E8 = 100.0f;
    fn_800DD9A0(e, lbl_80219800);
    e->valueFAC = 5000;
    e->velocity7AC.x = 0.0f;
    e->velocity7AC.y = 0.0f;
    if (e->state95 == 1) {
        e->velocity7AC.z = 80.0f;
    } else {
        e->velocity7AC.z = 180.0f;
    }
    e->value796 = 0;
    if (BOOSTED && GAME->value52453 != 0) {
        e->alpha277 = 0xFF;
        e->flags8C |= 4;
        e->velocity7AC.z = 2.0f;
    } else {
        e->alpha277 -= 0x19;
        if (e->alpha277 <= 0x19) {
            e->flags8C &= ~4;
        }
        e->velocity7AC.z += 6.4f;
        if (e->velocity7AC.z > 180.0f) {
            e->velocity7AC.z = 180.0f;
        }
    }
    fn_800E348C(e, 0, 0, 1, 0);
    if (!BOOSTED || GAME->value52453 == 0) {
        e->flags8C &= ~4;
    }
    fn_800FE8C0(e, 1, 0);
    effect = fn_800F47C8(-1, 7, 0xBF, 0, 0xFF, 0.0f, 0.0f, 0.0f, -40.0f, 0x202, 0);
    if (effect != NULL) {
        fn_800EA618(&effect->link250, e, 0);
        effect->scale.x += effect->scale.x;
        effect->scale.y += effect->scale.y;
        effect->scale.z += effect->scale.z;
    }
    e->value7F6 = 4;
    e->value7F4 = 4;
}
