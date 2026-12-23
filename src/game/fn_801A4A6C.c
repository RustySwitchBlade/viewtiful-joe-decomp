#include "game.h"

/* The fields of an object that this file touches. */
typedef struct Thing {
    u8 pad0[0x84];
    s32 value84;
    u8 pad88[0xC8 - 0x88];
    s32 valueC8;
    u8 padCC[0x114 - 0xCC];
    u8 data114[0x178 - 0x114];
    u32 flags178;
    u8 pad17C[0x2C1 - 0x17C];
    u8 kind2C1;
} Thing;
void fn_801A7E04(Thing *);
void fn_801A9BEC(s32, void *, u32, s32);
void fn_801A71E4(Thing *, s32);
void fn_801A6E94(Thing *, s32);
void fn_801A6B70(Thing *, s32, s32);
void fn_801A723C(Thing *, s32, void *, s32, s32);
void fn_800E2288(void);
void fn_801A829C(void);

void fn_801A4A6C(Thing *thing)
{
    fn_801A7E04(thing);
    if (thing->flags178 & 0x40) fn_801A9BEC(4, thing->data114, 0x805C8000, 0);
    switch (thing->kind2C1) {
    case 1:
        fn_801A71E4(thing, *(s32 *)((u8 *)lbl_803381B0 + 0x18));
        fn_801A723C(thing, thing->valueC8, (u8 *)lbl_803381B0 + 0x1A58, 1, 0);
        break;
    case 2:
        fn_801A6E94(thing, *(s32 *)((u8 *)lbl_803381B0 + 0x18));
        fn_801A723C(thing, thing->valueC8, (u8 *)lbl_803381B0 + 0x1A58, 0, 0);
        break;
    default:
        fn_801A6B70(thing, thing->value84, thing->valueC8);
        fn_801A6E94(thing, *(s32 *)((u8 *)lbl_803381B0 + 0x18));
        fn_801A723C(thing, thing->valueC8, (u8 *)lbl_803381B0 + 0x1A58, 0, 0);
        break;
    }
    if (thing->flags178 & 0x40) fn_800E2288();
    fn_801A829C();
}
