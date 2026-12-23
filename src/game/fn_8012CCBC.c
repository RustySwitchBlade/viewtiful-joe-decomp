/* A script controller's steps, keyed on state92. Step 0 spawns an actor of kind 0x4C at the first
   position and calls fn_800D7704; step 1 spawns one actor at each of the four positions once fn_8009F844 finds
   none of kind 0x4C; step 2 marks each of the four whose flags8C bit 0 is clear and, once all four are marked,
   spawns an actor of kind 0x80; step 3 advances state91. */
#include "game.h"

/* The spawned actors' fields. */
typedef struct Actor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90;
    u8 state91;
    u8 pad92[0xA8 - 0x92];
    f32 valueA8;
    u8 padAC[0x184 - 0xAC];
    f32 value184;
} Actor;

/* The script controller's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xD8 - 0x93];
    Actor *actorsD8[4];
    u8 padE8[0x1A0 - 0xE8];
    s16 marked1A0[4];
} Script;

Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F4E8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F844(s32);
void fn_800D7704(GameVec3, GameVec3, s32, s32);
void fn_800D79D8(void);
s32 fn_80129D10(s32, s32);
void fn_8012D010(Actor *, s32);
void fn_8018A990(s32);

void fn_8012CCBC(Script *script)
{
    s16 index = 0;
    s16 count = 0;
    GameVec3 positions[4] = {
        { 280.0f, -100.0f, 13000.0f },
        { 310.0f, -30.0f, 13100.0f },
        { 310.0f, -30.0f, 12400.0f },
        { 280.0f, -100.0f, 12300.0f },
    };
    GameVec3 from = { 0.0f, -200.0f, 12355.0f };
    GameVec3 to = { 0.0f, -200.0f, 13000.0f };
    s16 i;

    switch (script->state92) {
    case 0: {
        Actor *actor;
        index = 0;
        actor = fn_8009F3C4(-1, 0x6B747, 0x4C, 0, 0xFF, 3.1415927f, positions[index].x, positions[index].y,
                            positions[index].z, 0x100211, 0xFF, 1);
        if (actor != NULL) {
            fn_8012D010(actor, index);
            fn_800D7704(from, to, 1, 1);
            script->state92++;
        }
        break;
    }
    case 1:
        if (fn_8009F844(0x4C) == NULL) {
            for (i = 0; i < 4; i++) {
                script->actorsD8[i] = fn_8009F3C4(-1, 0x6B747, 0, 0, 0xFF, 3.1415927f, positions[index].x,
                                                  positions[index].y, positions[index].z, 0x100211, 0xFF, 1);
                if (script->actorsD8[i] != NULL) {
                    fn_8012D010(script->actorsD8[i], index);
                }
                index++;
            }
            fn_8018A990(1);
            script->state92++;
            fn_800D79D8();
        }
        break;
    case 2: {
        Actor *actor;
        for (i = 0; i < 4; i++) {
            actor = script->actorsD8[i];
            if (actor != NULL && script->marked1A0[i] == 0 && !(actor->flags8C & 1)) {
                script->marked1A0[i] = 1;
            }
            count += script->marked1A0[i];
        }
        if (count > 3) {
            actor = fn_8009F4E8(-1, 0x40047, 0x80, 0, 1, 0.0f, 0.0f, 0.0f, 12700.0f, 0x1000202, 0xFF, 0);
            if (actor != NULL) {
                actor->valueA8 = 70.0f;
                actor->value184 = 600.0f;
                actor->state91 = 1;
                fn_80129D10(0, 0x5E);
                script->state92++;
            }
        }
        break;
    }
    case 3:
        script->state91++;
        break;
    }
}
