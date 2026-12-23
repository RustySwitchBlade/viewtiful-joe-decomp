#include "types.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[2];
    u8 value2;
    u8 value3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} ActionEntry;

int fn_800E348C(Player *, int, int, int, int);
int fn_80129E1C(Player *, u16, int);

/*
 * Calls fn_80129E1C for each of sound5 and sound7 that is not 0xFF, then fn_800E348C with value2 and value3. The code
 * needs a 16-bit second parameter in this file's prototype of fn_80129E1C.
 */
void fn_800FE664(Player *e, ActionEntry *entry)
{
    if (entry->sound5 != 0xFF) {
        fn_80129E1C(e, entry->sound5, 0);
    }
    if (entry->sound7 != 0xFF) {
        fn_80129E1C(e, entry->sound7, 0);
    }
    fn_800E348C(e, entry->value2, 0, 0x10, entry->value3);
}
