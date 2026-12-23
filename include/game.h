#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "game_entity.h"

/*
 * The game's main work area. A pointer to it lives in .sbss at 0x803381B0 and is by far
 * the most used global (5000+ references). Only fields seen in decompiled code are named;
 * keep the pads in step with their offsets when adding fields.
 */
typedef struct GameSub {
    u8 pad0[0x18C];
    f32 val; /* 0x18C */
} GameSub;

/* 0x2C-byte records; fn_800E0744 sets defaults for one. Field meanings unknown. */
typedef struct GameRecord2C {
    s32 value0;
    f32 value4, value8, valueC, value10;
    u8 pad14[0x18 - 0x14];
    f32 value18;
    u8 pad1C[0x24 - 0x1C];
    s32 value24;
    u8 pad28[0x2C - 0x28];
} GameRecord2C;

typedef struct Game {
    u8 pad0[0x10];
    GameWorldObject* worldObjects;
    u8 pad14[0x18 - 0x14];
    GameRecord2C* records18;
    u8 pad1C[0x44 - 0x1C];
    u32 worldObjectCount;
    u8 pad48[0xA4 - 0x48];
    u32 viewportX, viewportY, viewportWidth, viewportHeight;
    u32 frameCount;  /* 0xB4: incremented once per frame by main() */
    u8 pad1[0xC0 - 0xB8];
    u8 unkC0;        /* 0xC0: set to 1 by the startup state StartupState */
    u8 padC1;
    u16 unkC2;       /* 0xC2: set to 0xD37 by StartupState */
    void* frameBuffer0; /* 0xC4 */
    void* frameBuffer1; /* 0xC8 */
    void* nextFrameBuffer; /* 0xCC */
    u32 lastRetrace; /* 0xD0: VI retrace count when the last frame ended */
    union {
        u32 word;
        struct { u16 high, low; } halves;
    } unkD4;
    u8 padD8[0xE0 - 0xD8];
    u8 resetArea[0x574 - 0xE0];
    u32 flags574;    /* 0x574: bit 0x40000 picks StartupState's next state */
    u8 pad578[0x580 - 0x578];
    void* unk580;    /* 0x580: set to 0x808D0000 (a heap address) */
    u32 unk584;      /* 0x584 */
    u32 unk588, unk58C;
    u8 pad590[0x594 - 0x590];
    u32 unk594, unk598, unk59C, unk5A0;
    u8 pad5A4[0x9C8 - 0x5A4];
    s32 value9C8;
    u8 pad9CC[0xA48 - 0x9CC];
    u32 unkA48, unkA4C;
    u8 padA50[0xA54 - 0xA50];
    void* unkA54;
    void* unkA58;
    u8 padA5C[0xA70 - 0xA5C];
    u32 flagsA70;
    u8 padA74[0xA78 - 0xA74];
    u32 flagsA78;
    u8 padA7C[0xA80 - 0xA7C];
    u32 flagsA80;
    u8 padA84[0xA8C - 0xA84];
    u32 flagsA8C;
    u32 flagsA90;
    u8 padA94[0xA98 - 0xA94];
    u32 flagsA98;
    u8 padA9C[0xAA4 - 0xA9C];
    u32 flagsAA4;
    u32 flagsAA8;
    u32 flagsAAC;
    u32 flagsAB0;
    u8 padAB4[0xAF0 - 0xAB4];
    u32 flagsAF0;
    u8 padAF4[0xC58 - 0xAF4];
    u32 flagsC58;
    u32 flagsC5C;
    u8 padC60[0xC78 - 0xC60];
    GameEntity* entityListC78; /* linked through next784 */
    u8 padC7C[0xC8C - 0xC7C];
    u8 modeC8C;
    u8 padC8D[0xC9C - 0xC8D];
    f32 period;      /* 0xC9C: wrap period used by fn_80032EF8 */
    union {
        u32 word;
        u8 rgba[4];
    } clearColor; /* 0xCA0 */
    u8 padCA4[0x19E8 - 0xCA4];
    GameVec3 position19E8;    /* the camera's eye */
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;    /* the camera's look-at point */
    u8 pad1AC4[0x1BA8 - 0x1AC4];
    f32 value1BA8;
    u8 pad1BAC[0x1BB4 - 0x1BAC];
    f32 value1BB4;
    u8 pad1BB8[0x1BBC - 0x1BB8];
    f32 value1BBC;
    u8 pad1BC0[0x1BC8 - 0x1BC0];
    f32 value1BC8;
    f32 out;         /* 0x1BCC */
    u8 pad4[0x1BFC - 0x1BD0];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x1DCC - 0x1C04];
    GameSub* sub;    /* 0x1DCC */
    u8 pad1DD0[0x1E34 - 0x1DD0];
    s16 value1E34;
    u8 pad1E36[0x52430 - 0x1E36];
    u16 value52430;
    u8 pad52432[0x5244E - 0x52432];
    u8 value5244E;
    u8 pad5244F[0x52453 - 0x5244F];
    u8 value52453;
    u8 pad52454[0x5245A - 0x52454];
    u8 value5245A;
    u8 pad5245B[0x5246E - 0x5245B];
    u16 value5246E;
    u16 value52470;
    u8 pad52472[0x52478 - 0x52472];
    f32 value52478;
    u8 pad5247C[0x52484 - 0x5247C];
    f32 value52484;
    u8 pad52488[0x52620 - 0x52488];
} Game;

extern Game* lbl_803381B0;

/* Status flags; (flags & 0x28000000) == 0x08000000 makes main() restart its loop. */
extern u32 lbl_803381B4;

#endif
