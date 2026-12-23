/* A script's steps, keyed on state91. Step 0 caps state92 of the actor list's entry 2 while its state94 is 0x43,
   and waits for bit 0x200000 of flagsAB0; step 1 raises the player's value7EC each call until position184.y equals
   referenceY; steps 2, 4 and 5 call fn_8012CAB8, fn_8012CCBC and fn_8019CF9C; step 3 sets bit 0x08000000 of
   flagsC5C. */
#include "game.h"

/* The script's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
} Script;

/* One 0x1270-byte entry of the game's actor list. */
typedef struct Actor {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93;
    u8 state94;
    u8 pad95[0x1270 - 0x95];
} Actor;

/* The word of Game that game.h does not name. */
typedef struct ActorGame {
    u8 pad0[4];
    Actor *actors4;
} ActorGame;

void fn_8009FC80(void);
void fn_8009FEC0(s32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8012CAB8(Script *);
void fn_8012CCBC(Script *);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

void fn_8012C8E4(Script *script)
{
    GameEntity *player = &lbl_802C6280;
    Actor *actor = &((ActorGame *)lbl_803381B0)->actors4[2];

    switch (script->state91) {
    case 0:
        if (actor != NULL && actor->state94 == 0x43 && actor->state92 > 2) {
            actor->state92 = 8;
        }
        if (lbl_803381B0->flagsAB0 & 0x200000) {
            fn_8018A344(1, 0);
            fn_8009FEC0(0x4C, 3, 4);
            fn_8009FEC0(0x43, 3, 6);
            fn_8009FEC0(0x8F, 3, 6);
            fn_8009FEC0(0x73, 3, 6);
            fn_8009FEC0(0x3B, 3, 6);
            if (player->referenceY != player->position184.y) {
                fn_800F93A4(player, 5, 0, 0, 10);
            }
            script->state91++;
        }
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 0, 10);
            script->state91++;
        }
        break;
    case 2:
        fn_8012CAB8(script);
        break;
    case 3:
        fn_8009FC80();
        fn_8018A744(script, 0);
        lbl_803381B0->flagsC5C |= 0x08000000;
        script->state91++;
        break;
    case 4:
        fn_8012CCBC(script);
        break;
    case 5:
        fn_8019CF9C(script);
        break;
    }
}
