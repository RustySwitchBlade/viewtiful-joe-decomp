#include "game.h"

typedef struct Target {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x97 - 0x90];
    u8 kind97;
    u8 pad98[0x1260 - 0x98];
    u16 value1260;
} Target;

typedef struct Effect {
    u8 pad0[0xA4];
    u8 stateA4;
    u8 padA5[0xD0 - 0xA5];
    u32 flagsD0;
    u8 padD4[0x220 - 0xD4];
    u16 value220;
    u8 pad222[0x258 - 0x222];
    Target *target;
} Effect;

s32 fn_800C3358(Effect *effect, u32);
void fn_800C42C4(Effect *effect);
void fn_8019CAC0(Effect *effect);
extern void (*lbl_80221104[])(Effect *effect);

/* Sets flag 1 without a target, when the target's flag 1 is clear, or, for an effect of type 6 (fn_800C3358), when a
   target of kind 3 has a value1260 other than the effect's value220. With the flag set it only calls fn_8019CAC0,
   else the function for stateA4 and fn_800C42C4. dead is never set here; the original tests it all the same. */
void fn_800C9A68(Effect *effect)
{
    Target *target = effect->target;
    int dead = 0;

    if (target == 0 || !(target->flags8C & 1)) {
        effect->flagsD0 |= 1;
    } else if (target->kind97 == 3 && fn_800C3358(effect, 6) && target->value1260 != effect->value220) {
        effect->flagsD0 |= 1;
    }
    if (effect->flagsD0 & 1) {
        fn_8019CAC0(effect);
        return;
    }
    lbl_80221104[effect->stateA4](effect);
    fn_800C42C4(effect);
    if (dead != 0) {
        fn_8019CAC0(effect);
    }
}
