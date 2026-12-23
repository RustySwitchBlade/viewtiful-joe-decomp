/* Moves timerAC between 0.3 and 1.0 through state91: hold, rise, hold, fall. While it is above zero, spawns an
   object at vector19C every four time units and plays a sound on every third one, both scaled by timerAC.
   With state95 at 1 it stays at 1.0 instead, and the object and the sound differ. State95 0 calls fn_800DFE40 for
   a line 500 long from vector19C while timerAC is at least 0.9; state95 1 tests the player against a box. */
#include "game.h"

/* The entity fields used here; of these game_entity.h lacks only angle1AC. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x91 - 0x6C];
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0xA2 - 0x96];
    s16 countA2;
    f32 valueA4;
    u8 padA8[0xAC - 0xA8];
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x19C - 0xB4];
    GameVec3 vector19C;
    u8 pad1A8[0x1AC - 0x1A8];
    f32 angle1AC;
    u8 pad1B0[0x7B4 - 0x1B0];
    f32 value7B4;
} Emitter;

typedef struct {
    u8 pad0[0x58];
    GameVec3 vector58;
    GameVec3 vector64;
    u8 pad70[0xB4 - 0x70];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
} Emitted;

extern f32 lbl_80338178;

void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
u32 fn_8019D630(void);
void fn_800DFE40(void *entity, GameVec3 *start, GameVec3 *end, s32);
void fn_80193028(GameVec3 point, GameVec3 center, GameVec3 radius, s32 bit);
Emitted *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(Emitted *, u32, s32, s32, s32, f32, f32, f32, f32);
int fn_80129E1C(Emitter *, int, int);
void fn_8012A094(s32, s16);

void fn_800BAF44(Emitter *e)
{
    GameMatrix matrix;
    GameVec3 offset;
    GameVec3 radius = {0.0f, 150.0f, 400.0f};
    s32 handle = 0;
    s32 type = 0x126;
    Emitted *object;

    switch (e->state91) {
    case 0:
        e->valueA4 += lbl_80338178;
        e->timerAC = 0.3f;
        if (e->valueA4 >= 120.0f) {
            e->state91++;
            e->valueA4 = 0.0f;
        }
        break;
    case 1:
        e->timerAC += lbl_80338178 * 0.02f;
        if (e->timerAC >= 1.0f) {
            e->timerAC = 1.0f;
            e->state91++;
        }
        break;
    case 2:
        e->valueA4 += lbl_80338178;
        e->timerAC = 1.0f;
        if (e->valueA4 >= 120.0f) {
            e->state91++;
            e->valueA4 = 0.0f;
        }
        break;
    case 3:
        e->timerAC -= lbl_80338178 * 0.02f;
        if (e->timerAC <= 0.3f) {
            /* Matching aid: without the pin the compiler stores the register that holds handle's zero. */
            register u8 next asm("r0");

            next = 0;
            e->timerAC = 0.3f;
            e->state91 = next;
        }
        break;
    }

    if (e->state95 == 0) {
        if (e->timerAC >= 0.9f) {
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 500.0f;
            PSMTXRotRad(matrix, 'y', e->angle1AC);
            PSMTXMultVec(matrix, &offset, &offset);
            PSVECAdd(&e->vector19C, &offset, &offset);
            fn_800DFE40(e, &e->vector19C, &offset, 0x2000000);
        }
    } else if (e->state95 == 1) {
        e->state91 = 0;
        e->timerAC = 1.0f;
        e->valueA4 = 0.0f;
        fn_80193028(lbl_802C6280.position184, e->position60, radius, 0);
    }

    if (e->timerAC > 0.0f) {
        e->timerB0 += lbl_80338178;
        if (e->timerB0 >= 4.0f) {
            e->timerB0 = 0.0f;
            if (e->state95 == 0) {
                type = 0x126;
            }
            if (e->state95 == 1) {
                type = 0x3D0;
            }
            object = fn_800C513C(type, 0, &e->vector19C);
            if (object != NULL) {
                if (e->state95 == 0) {
                    fn_800C52FC(object, 0x8000, 0xFD, 8, 5, 1.0f, e->timerAC * 4.0f,
                                e->timerAC * 0.02f, 0.0f);
                }
                if (e->state95 == 1) {
                    fn_800C52FC(object, 0x8000, 0xFD, 8, 5, 1.0f, e->timerAC * 3.0f,
                                e->timerAC * 0.02f, 0.0f);
                }
                if (e->state95 == 1) {
                    object->flags10C = 0x1040400;
                    object->valueB4 = e->value7B4;
                    object->valueC4 = 0.98f;
                    object->flagsD0 |= 0x100000;
                    if (fn_8019D630() & 1) {
                        object->flagsD0 |= 4;
                    }
                    if (fn_8019D630() & 1) {
                        object->flagsD0 |= 2;
                    }
                    offset.x = e->timerAC * 0.0f;
                    offset.y = e->timerAC * 0.0f;
                    offset.z = e->timerAC * 20.0f;
                    PSMTXRotRad(matrix, 'y', e->angle1AC);
                    PSMTXMultVec(matrix, &offset, &offset);
                    object->vector58 = offset;
                    offset.x = e->timerAC * 0.0f;
                    offset.y = e->timerAC * 0.5f;
                    offset.z = e->timerAC * 0.0f;
                    object->vector64 = offset;
                } else {
                    offset.x = e->timerAC * 0.0f;
                    offset.y = e->timerAC * 0.0f;
                    offset.z = e->timerAC * 25.0f;
                    PSMTXRotRad(matrix, 'y', e->angle1AC);
                    PSMTXMultVec(matrix, &offset, &offset);
                    object->vector58 = offset;
                    offset.x = e->timerAC * 0.0f;
                    offset.y = e->timerAC * 0.5f;
                    offset.z = e->timerAC * 0.0f;
                    object->vector64 = offset;
                }
            }
            if (--e->countA2 <= 0) {
                e->countA2 = 3;
                if (e->state95 == 0) {
                    handle = fn_80129E1C(e, 0, 0);
                }
                if (e->state95 == 1) {
                    handle = fn_80129E1C(e, 1, 0);
                }
                fn_8012A094(handle, e->timerAC * 120.0f);
            }
        }
    }
}
