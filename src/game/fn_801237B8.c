#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_802DE2F4[];
u32 SYNGetActiveNotes(void *);
void SYNQuitSynth(void *);

void fn_801237B8(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *entry = lbl_802DE2F4 + i * 0x327C;
        if (AT(u16, entry, 0) != 0 && !(AT(u16, entry, 0) & 0x10)) {
            if (SYNGetActiveNotes(entry + 0x24) == 0) {
                SYNQuitSynth(entry + 0x24);
                AT(u16, entry, 0) = 0;
            }
        }
    }
}
