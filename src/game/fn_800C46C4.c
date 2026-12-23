#include "game.h"

typedef struct Owner {
    u8 pad0[0x8C];
    u32 flags8C;
} Owner;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    GameVec3 previousPosition4C;
    u8 pad58[0x74 - 0x58];
    GameVec3 rotation;
    u8 pad80[0xC9 - 0x80];
    s8 valueC9;
    u8 padCA[0xD0 - 0xCA];
    u32 flagsD0;
    u8 padD4[0x110 - 0xD4];
    void (*callback110)(void);
    u8 pad114[0x258 - 0x114];
    Owner *owner258;
    u8 pad25C[0x264 - 0x25C];
    GameVec3 value264;
    GameVec3 value270;
    GameVec3 value27C;
    GameVec3 value288;
    GameVec3 value294;
    GameVec3 value2A0;
    GameVec3 value2AC;
    GameVec3 value2B8;
    GameVec3 value2C4;
    u8 pad2D0[0x388 - 0x2D0];
} Effect;

typedef struct EffectGame {
    u8 pad0[0x10];
    Effect *effects;
    u8 pad14[0x44 - 0x14];
    u32 count;
    u8 pad48[0xA80 - 0x48];
    u32 flagsA80;
    u8 padA84[0x4C2E0 - 0xA84];
    u32 bits4C2E0[10];
} EffectGame;

#define GAME ((EffectGame *)lbl_803381B0)

extern void (*lbl_80220F40[])(Effect *);

void fn_800C3C08(void);
s32 fn_8009FF98(Effect *e, s32);

/*
 * Calls the handler for valueC9 of every effect whose bit is set and for which fn_8009FF98 returns 0, then, the first
 * time only, copies its position, its rotation and four other vectors. While flag 8 of flagsA80 is set, effects with
 * the callback fn_800C3C08 are skipped. Sets flag 1 first when the effect has an owner whose flag 1 is clear.
 */
void fn_800C46C4(void)
{
    s32 i;
    u32 *bits = GAME->bits4C2E0;

    for (i = 0; i < GAME->count; i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            Effect *e = &GAME->effects[i];
            if (fn_8009FF98(e, 2) != 0) continue;
            if ((GAME->flagsA80 & 8) && e->callback110 == fn_800C3C08) continue;
            if (e->owner258 != NULL && !(e->owner258->flags8C & 1)) {
                e->flagsD0 |= 1;
            }
            lbl_80220F40[e->valueC9](e);
            if (!(e->flagsD0 & 0x10000000)) {
                e->flagsD0 |= 0x10000000;
                e->previousPosition4C = e->position;
                e->value2AC = e->rotation;
                e->value2A0 = e->value27C;
                e->value2C4 = e->value288;
                e->value294 = e->value264;
                e->value2B8 = e->value270;
            }
        }
    }
}
