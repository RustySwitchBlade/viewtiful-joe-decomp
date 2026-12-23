#include "game.h"

/* The memory card state that fn_80009194 clears and points lbl_80338100 at. */
typedef struct CardState {
    u8 pad0[0x14];
    s32 result[2];
    s32 value1C[2];
    s32 memSize[2];
    s32 sectorSize[2];
} CardState;

extern CardState *lbl_80338100;
s32 CARDProbeEx(s32 chan, s32 *memSize, s32 *sectorSize);

/* Probes both memory card slots and records the results. A sector size other than 0x2000 is recorded as -2. */
s32 fn_800091D4(void)
{
    s32 result;
    CardState *card;

    result = CARDProbeEx(0, &lbl_80338100->memSize[0], &lbl_80338100->sectorSize[0]);
    switch (result) {
    default:
        card = lbl_80338100;
        card->value1C[0] = 0;
        break;
    case -3:
        card = lbl_80338100;
        card->value1C[0] = -2;
        break;
    case 0:
        card = lbl_80338100;
        if (card->sectorSize[0] != 0x2000) {
            card->result[0] = -2;
            goto second;
        }
        break;
    }
    card->result[0] = result;
second:
    result = CARDProbeEx(1, &lbl_80338100->memSize[1], &lbl_80338100->sectorSize[1]);
    switch (result) {
    default:
        card = lbl_80338100;
        card->value1C[1] = 0;
        break;
    case -3:
        card = lbl_80338100;
        card->value1C[1] = -2;
        break;
    case 0:
        card = lbl_80338100;
        if (card->sectorSize[1] != 0x2000) {
            card->result[1] = -2;
            goto done;
        }
        break;
    }
    card->result[1] = result;
done:
    return 0;
}
