#include "game.h"
#include "game_entity.h"

typedef struct SubObject {
    u8 pad0[0xC0];
    u8 *objectC0;
    u8 padC4[0x102 - 0xC4];
    s16 value102;
} SubObject;

void fn_800518BC(GameEntity *, f32);
void fn_800A270C(GameEntity *, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_8004D6F4(GameEntity *, s32, s32);

#define STATE(n) (((u8 *)e)[0xFA8 + (n)])

void fn_8004DB70(GameEntity *e) {
    SubObject *sub = (SubObject *)((u8 *)e + 0x5E8);
    u8 *obj;
    u32 flags;

    if (e->kind90 == 3 || sub->value102 == 0 || e->state830 == 0xFF) {
        return;
    }
    fn_800518BC(e, 0.0f);
    e->flags7A8 &= ~0x20;
    obj = sub->objectC0;
    switch (e->mode9B4) {
    case 2:
        if (e->timer7DC > 0.0f) {
            fn_800A270C(e, 10);
            fn_8004D6F4(e, 2, 3);
        } else if (e->flags9B6 & 0x40) {
            fn_800A270C(e, 10);
            if (*(u32 *)(obj + 0x5C) & 0x10000) {
                e->index9C4++;
            } else {
                e->index9C4 = 0;
            }
            if (e->index9C4 <= 3) {
                fn_800FE8D8(e, STATE(0), STATE(1), STATE(2), STATE(3));
            } else {
                e->index9C4 = 0;
                e->flags7A8 |= 0x10;
                fn_8004D6F4(e, 2, 3);
            }
        } else {
            fn_800A270C(e, 100);
            fn_8004D6F4(e, 2, 0);
        }
        break;
    case 1:
    case 3:
        if (e->timer7DC > 0.0f) {
            fn_800A270C(e, 100);
            fn_8004D6F4(e, 2, 0);
            return;
        }
        if (*(u32 *)(obj + 0x38) & 0x100) {
            e->value9DC -= 5.0f;
        } else {
            flags = lbl_803381B0->flagsAA4;
            if ((flags & 0x41000000) == 0x41000000) {
                e->value9DC -= 2.0f;
            } else if (flags & 0x40000000) {
                e->value9DC -= 1.0f;
            } else if (flags & 0x01000000) {
                e->value9DC -= 1.0f;
            } else if (flags & 0x08000000) {
                e->value9DC -= 0.3f;
            } else {
                e->value9DC -= 0.5f;
            }
        }
        if (e->value9DC < 6.0f && !(e->flags9B6 & 0x80)) {
            e->flags9B6 |= 0x80;
            fn_8004D6F4(e, 1, 4);
        } else {
            fn_8004D6F4(e, 1, 12);
        }
        return;
    case 0:
        if (e->timer7DC > 0.0f) {
            fn_800A270C(e, 100);
            fn_8004D6F4(e, 2, 3);
        } else if (*(s16 *)&e->value1050 != 0) {
            e->flags9B6 = 0;
            fn_800FE8D8(e, STATE(0), STATE(1), STATE(2), STATE(3));
            return;
        } else {
            fn_800A270C(e, 100);
            fn_8004D6F4(e, 2, 3);
        }
        break;
    }
    if (e->valueFAC <= 0) {
        e->timer9D4 = 0.0f;
        fn_8004D6F4(e, 3, 0);
    }
}
