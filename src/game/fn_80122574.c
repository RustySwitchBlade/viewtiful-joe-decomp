#include "game.h"

typedef struct ARQRequest {
    u8 pad0[0x20];
} ARQRequest;

typedef struct SoundGlobals {
    u8 pad0[0xC];
    u32 aramBase;
    u8 pad10[0x70];
    ARQRequest request;
    volatile s32 busy;
} SoundGlobals;

extern SoundGlobals lbl_802D95C0;
extern u8 lbl_802D94C0[0x100];

/* The assembler name keeps the compiler from treating the call as its built-in memset. */
void *game_memset(void *dest, int value, u32 size) __asm__("memset");
void DCFlushRange(void *address, u32 size);
void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    void (*callback)(void));
void fn_801225FC(void);

/* Clears the first 0x100 bytes of the sound area in ARAM and waits for the transfer. */
void fn_80122574(void)
{
    SoundGlobals *sound = &lbl_802D95C0;

    game_memset(lbl_802D94C0, 0, sizeof(lbl_802D94C0));
    DCFlushRange(lbl_802D94C0, sizeof(lbl_802D94C0));
    sound->busy = 1;
    ARQPostRequest(&sound->request, 0, 0, 1, (u32)lbl_802D94C0, sound->aramBase, sizeof(lbl_802D94C0), fn_801225FC);
    while (sound->busy != 0) {
    }
}
