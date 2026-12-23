#include "game.h"

typedef f32 Mtx[3][4];

/* The object at 0x258 of an effect: only the fields used here. */
typedef struct EffectOwner {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0xC0 - 0x90];
    u32 flagsC0;
    u8 padC4[0x178 - 0xC4];
    u32 flags178;
} EffectOwner;

/* The effect record (0x388 bytes): only the fields used here. */
typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;       /* 0x40 */
    u8 pad4C[0x8C - 0x4C];
    f32 (*matrix8C)[4];      /* 0x8C */
    u8 pad90[0xD0 - 0x90];
    u32 flags;               /* 0xD0 */
    u8 padD4[0x110 - 0xD4];
    s32 draw;                /* 0x110: address of the effect's draw function */
    u8 pad114[0x226 - 0x114];
    u16 level;               /* 0x226: depth level; 0xFFFF when it is worked out from the position */
    u8 pad228[0x22C - 0x228];
    u32 value22C;            /* 0x22C */
    GameVec3 vector230;      /* 0x230 */
    u8 pad23C[0x258 - 0x23C];
    EffectOwner *owner;      /* 0x258 */
    f32 (*matrix25C)[4];     /* 0x25C */
    u8 pad260[0x388 - 0x260];
} Effect;

typedef struct EffectGame {
    u8 pad0[0x10];
    Effect *effects;         /* 0x10 */
    u8 pad14[0x44 - 0x14];
    u32 count;               /* 0x44 */
    u8 pad48[0xA80 - 0x48];
    u32 flagsA80;            /* 0xA80 */
    u8 padA84[0x19E8 - 0xA84];
    GameVec3 eye;            /* 0x19E8 */
    u8 pad19F4[0x4C2E0 - 0x19F4];
    u32 usedBits[1];         /* 0x4C2E0: a bit per entry of effects; the length is not known */
} EffectGame;
#define GAME ((EffectGame *)lbl_803381B0)

s32 fn_8009FF98(Effect *, u32);
void PSMTXMultVec(Mtx, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
void fn_800F89C4(Mtx, GameVec3);
s32 fn_800D31B8(GameVec3 *, s32);
s32 fn_801A49F4(Effect *, s32);
void fn_800D3268(Effect *, s32, s32, s32);
void fn_800C3C08(Effect *);

/* Queues every effect in use for drawing with fn_800D3268, except those its flags, its owner's flags or
   fn_8009FF98 rule out, and those drawn by fn_800C3C08 while flag 0x40 of flagsA80 is set. The depth level is
   the effect's own or comes from its position: transformed by matrix25C (flag 0x40) or else matrix8C (flag
   0x10), plus vector230 turned about y by the angle to the camera eye. Flags
   0x1000000 and 0x2000000 use the level just before or after the owner's instead. */
void fn_800C3370(void)
{
    u32 *bits = GAME->usedBits;
    GameVec3 at;
    GameVec3 rotation;
    Mtx turn;
    s32 i;

    for (i = 0; (u32)i < GAME->count; i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            Effect *e = &GAME->effects[i];
            s32 level;
            EffectOwner *owner;
            u32 flags;

            if (e->flags & 0x1000) continue;
            if ((GAME->flagsA80 & 0x40) && e->draw == (s32)fn_800C3C08) continue;
            if (!(e->flags & 0x4000000) && e->owner != 0) {
                owner = e->owner;
                if (!(owner->flags8C & 4)) continue;
                if (!(owner->flags178 & 0x40000)) continue;
            }
            if (fn_8009FF98(e, 4)) continue;
            if (e->level == 0xFFFF) {
                if (e->flags & 0x200000) continue;
                at = e->position;
                if (e->flags & 0x10) PSMTXMultVec(e->matrix8C, &e->position, &at);
                if (e->flags & 0x40) PSMTXMultVec(e->matrix25C, &e->position, &at);
                rotation.y = fn_800E91BC(&at, &GAME->eye);
                rotation.x = 0.0f;
                rotation.z = 0.0f;
                fn_800F89C4(turn, rotation);
                rotation.x = e->vector230.x;
                rotation.y = e->vector230.y;
                rotation.z = e->vector230.z;
                PSMTXMultVec(turn, &rotation, &rotation);
                PSVECAdd(&rotation, &at, &at);
                level = fn_800D31B8(&at, 0);
            } else {
                level = e->level;
            }
            if (e->flags & 0x1000000) level = fn_801A49F4(e, -1);
            if (e->flags & 0x2000000) level = fn_801A49F4(e, 1);
            flags = e->value22C | 1;
            if (!(e->flags & 0x80000)) flags |= 0x10000;
            owner = e->owner;
            if (owner != 0 && (owner->flagsC0 & 0x20000)) flags |= 0x20000;
            fn_800D3268(e, e->draw, level, flags);
        }
    }
}
