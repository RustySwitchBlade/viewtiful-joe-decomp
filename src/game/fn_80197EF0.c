#include "game.h"

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x90];
    u8 kind90;
    u8 pad91[0x1A4 - 0x91];
    s16 value1A4;
} Ctl;

/* The block at Game+0xDF20. */
typedef struct {
    u32 flags;
    u8 pad4[0x10 - 0x4];
    s32 value10;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0xDF20 - 0xF8];
    Marker markerDF20;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

/* Sets bit 0 of the word at Game+0xF4 and, if its bit 3 is set, clears that and sets the controller's
   value1A4; then sets up the block at Game+0xDF20 and the controller's kind90. */
void fn_80197EF0(Ctl *e) {
    Marker *marker = &GW->markerDF20;

    GW->flagsF4 |= 1;
    if (GW->flagsF4 & 8) {
        GW->flagsF4 &= ~8;
        e->value1A4 = 1;
    }
    marker->flags |= 2;
    marker->value10 = 0xB0;
    e->kind90 = 1;
}
