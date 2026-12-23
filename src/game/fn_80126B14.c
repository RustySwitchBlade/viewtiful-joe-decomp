#include "game.h"

typedef struct SoundProgram {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[8];
    s32 sample;
    u8 pad14[4];
} SoundProgram;

typedef struct SoundSample {
    u8 pad0[0x4F];
    s8 unk4F;
} SoundSample;

/* The offsets count from the start of the header. */
typedef struct SoundHeader {
    u8 pad0[4];
    s32 mapOffset;
    s32 programOffset;
    s32 sampleOffset;
} SoundHeader;

typedef struct SoundBank {
    u8 pad0[8];
    SoundHeader *header;
    u8 padC[0x14];
} SoundBank;

SoundBank *fn_80126A34(u32 bank, u32 index);
u16 *fn_80126A70(u32 bank, u32 index);
s16 fn_80125FB0(s32);

/* Looks up the program of a bank entry through the header's map (row in the high byte of the entry's code, column in
   the low byte). Returns fn_80125FB0 of the program's word at 4 / 0x10000 if mode is 0, else the byte at 0x4F of its
   sample. */
s8 fn_80126B14(s32 bankIndex, s32 index, s32 mode) {
    SoundBank *bank = fn_80126A34(bankIndex, index);
    u16 code = *fn_80126A70(bankIndex, index);
    SoundHeader *header = bank->header;
    u16 (*map)[128] = (u16 (*)[128])((u8 *)header + header->mapOffset);
    SoundProgram *program = (SoundProgram *)((u8 *)header + header->programOffset);
    SoundSample *sample = (SoundSample *)((u8 *)header + header->sampleOffset);

    map += code >> 8;
    program += (*map)[code & 0xFF];
    sample += program->sample;
    if (mode == 0) {
        return fn_80125FB0(program->unk4 / 0x10000);
    }
    return sample->unk4F;
}
