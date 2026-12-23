#include "game.h"

typedef struct SoundProgram {
    u8 pad0[0x16];
    u16 flags;
} SoundProgram;

typedef struct SoundBank {
    u8 pad0[4];
    SoundProgram *programs;
    u8 pad8[0x18];
} SoundBank;

typedef struct SoundMessage {
    u8 pad0[8];
    u16 bank;
    u16 program;
} SoundMessage;

extern SoundBank lbl_802DDEB4[];

void fn_801239F8(SoundBank *bank, SoundProgram *program, SoundMessage *message);
void fn_80121294(SoundBank *bank, SoundProgram *program, SoundMessage *message);

/* Starts the program a message names: with fn_801239F8 if its flag 4 is set, otherwise with fn_80121294. */
void fn_80121238(SoundMessage *message)
{
    SoundBank *bank = &lbl_802DDEB4[message->bank];
    SoundProgram *program = bank->programs;

    program += message->program;
    if (program->flags & 4) {
        fn_801239F8(bank, program, message);
    } else {
        fn_80121294(bank, program, message);
    }
}
