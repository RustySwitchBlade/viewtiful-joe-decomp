/* Step 2 of the script fn_8012C8E4, itself in steps keyed on stateCE. Every call sets value1BFC and bit
   0x08000000 of flagsA78. Step 1 keeps cameraTarget1AF4 on the actor list's entry 2 and cameraPos1B00 on the player
   while timer9C runs, then sets the actor's state92 to 3; step 2 waits until that state92 is 7; step 3 waits for
   timer9C and leaves it at 0, so step 4 runs only once: it calls fn_80003480 and advances state91. */
#include "game.h"

/* The script's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    u16 timer9C;
    u8 pad9E[0xA2 - 0x9E];
    s16 valueA2;
    u8 padA4[0xCE - 0xA4];
    u8 stateCE;
} Script;

/* One 0x1270-byte entry of the game's actor list. */
typedef struct Actor {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0x19C - 0x93];
    GameVec3 position19C;
    u8 pad1A8[0x1270 - 0x1A8];
} Actor;

/* The fields of Game this function uses. */
typedef struct CameraGame {
    u8 pad0[4];
    Actor *actors4;
    u8 pad8[0xA78 - 8];
    u32 flagsA78;
    u8 padA7C[0x1AF4 - 0xA7C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 value1BFC;
} CameraGame;

#define GW ((CameraGame *)lbl_803381B0)

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_8009F65C(s32);

void fn_8012CAB8(Script *script)
{
    GameEntity *player = &lbl_802C6280;
    Actor *actor = &GW->actors4[2];

    GW->value1BFC = 0.5f;
    GW->flagsA78 |= 0x08000000;

    switch (script->stateCE) {
    case 0:
        script->timer9C = 40;
        script->stateCE++;
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        GW->cameraTarget1AF4.x = actor->position19C.x + 0.0f;
        GW->cameraTarget1AF4.y = actor->position19C.y + 200.0f;
        GW->cameraTarget1AF4.z = actor->position19C.z + 0.0f;
        GW->cameraPos1B00.x = player->vector19C.x + 0.0f;
        GW->cameraPos1B00.y = player->vector19C.y + 200.0f;
        GW->cameraPos1B00.z = player->vector19C.z + 0.0f;
        GW->value1B24 = 300.0f;
        if (--script->timer9C & 0x8000) {
            actor->state92 = 3;
            script->stateCE++;
        }
        break;
    case 2:
        if (script->valueA2 == 0 && actor->state92 == 7) {
            fn_80005378(2, 10, 20.0f);
            script->valueA2 = 1;
            script->stateCE++;
            script->timer9C = 60;
        }
        break;
    case 3:
        if (--script->timer9C & 0x8000) {
            script->timer9C = 0;
            script->stateCE++;
        }
        break;
    case 4:
        fn_800050EC(0, 3, 0);
        fn_8009F65C(1);
        fn_80003480();
        if (--script->timer9C & 0x8000) {
            script->stateCE++;
            script->timer9C = 80;
            script->state91++;
        }
        break;
    }
}
